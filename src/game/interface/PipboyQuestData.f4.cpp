// Functions of game/interface/PipboyQuestData in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <new.h>
#include <stdlib.h>
#include <stddef.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSTEventSource.h"
#include <windows.h>
#include <string.h>
#include <cstdint>
#include <cstddef>
#include <stdint.h>
#include <intrin.h>
#include "shared/QUEST_DATA.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "shared/PipboyDataGroup.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/PipboyValue.h"
#include "shared/BGSLocalizedString.h"
#include "TESObjectREFR.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/HandleManager.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSBinarySerializer.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/TESFullName.h"
#include "types/BGSQuestInstanceText.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSLocation.h"
#include "types/PipboyThrottleManager.h"
#include "types/QuestTargetArray.h"
#include "types/TESObjectCELL.h"
#include "types/TeleportPath.h"
#include "enums/BSContainer.h"
#include "enums/TESQuestEvent.h"
#include "enums/bnet_EventLogType.h"

// @f4 0x140c35120  game/interface/PipboyQuestData.cpp:161
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_Populate {
// PipboyQuestData::Populate: listens for quest events and rebuilds the Pip-Boy quest list: one entry
// per quest instance with an objective the journal shows, and one entry for all miscellaneous quests.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the class and member names and layouts of the stand-in types below; untouched ranges are gaps named by their offset)

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    // The index of the first item equal to the value, or -1.
    uint32_t Find(const T& arValue) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (size)
        {
            const T* pItem = static_cast<const T*>(data);
            do
            {
                if (uiIndex != (uint32_t)-1)
                    break;
                if (*pItem == arValue)
                    uiIndex = i;
                ++i;
                ++pItem;
            } while (i < size);
        }
        return uiIndex;
    }

    void push_back(const T& arValue)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        }
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
            {
                pItem->First = arValue.First;
                pItem->Second = arValue.Second;
            }
        }
    }
};

class TESQuest
{
public:
    uint8_t unknown000[0xf7];
    unsigned char data_ucQuestType;    // f7
};

class BGSQuestObjective
{
public:
    uint8_t unknown000[0x08];
    TESQuest* pOwnerQuest;  // 08
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;  // 00
    uint32_t uiInstanceID;          // 08
    uint32_t eInstanceState;            // 0c
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class TFirst, class TSecond>
inline bool operator==(const BSTTuple<TFirst, TSecond>& arLhs, const BSTTuple<TFirst, TSecond>& arRhs)
{
    return arLhs.First == arRhs.First && arLhs.Second == arRhs.Second;
}

class QuestMenuUtils
{
public:
    static bool IsValidForJournal(const BGSInstancedQuestObjective& arObjective);
};

template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class TItem, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<TItem> begin() { return BSTArrayIterator<TItem>(size == 0 ? 0 : static_cast<TItem*>(QBuffer())); }
    BSTArrayIterator<TItem> end() { return BSTArrayIterator<TItem>(size == 0 ? 0 : static_cast<TItem*>(QBuffer()) + size); }
};

class PlayerCharacter
{
public:
    uint8_t unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;    // 7d8
};
// The player's smart pointer (pPlayer), kept as a placeholder global.
extern NiPointer<PlayerCharacter> pPlayer_2;


namespace PlayerCharacterQuestEvent
{
    struct Event;
    void RegisterSink(BSTEventSink<Event>* apSink);    // PlayerCharacterQuestEvent::RegisterSink
}

namespace TESQuestEvent
{
    struct Event;
    void RegisterSink(BSTEventSink<Event>* apSink);    // TESQuestEvent::RegisterSink
}

class PipboyObject;

class PipboyArray
{
public:
    void Clear();
};


class PipboyQuestData : public PipboyDataGroup, public BSTEventSink<PlayerCharacterQuestEvent::Event>, public BSTEventSink<TESQuestEvent::Event>
{
public:
    virtual void Populate(bool abForce);

private:
    PipboyObject* GenerateStandardQuest(const BGSInstancedQuestObjective* apObjective);
    PipboyObject* GenerateMiscQuest();

public:
    unsigned int uiSortIndex;      // a8
    uint8_t unknown0AC[0xb0 - 0xac];
    PipboyArray& rQuestArray;      // b0
    uint8_t unknown0B8[0xe8 - 0xb8];
};

// src: PC_PDB_2019 0x140c35120
void PipboyQuestData::Populate(bool)
{
    PlayerCharacterQuestEvent::RegisterSink(this);
    TESQuestEvent::RegisterSink(this);
    rQuestArray.Clear();
    BSScrapArray<BSTTuple<TESQuest*, uint32_t> > questInfoArray;
    bool bHasMisc = false;  // Q14: whether any miscellaneous quest was seen, kept for the bytes (the PDB lists no such local); 472 B with it, 469 B generating the entry inside the loop
    for (BSTArrayIterator<BGSInstancedQuestObjective> it = pPlayer_2->listObjectives.begin(); it != pPlayer_2->listObjectives.end(); ++it)  // Q14: the walk over the player's objectives, kept for the bytes (the PDB lists no such local); 472 B with the iterator, 494 B as an indexed walk
    {
        BGSInstancedQuestObjective objInst = *it;
        TESQuest* pQuest = objInst.pObjective->pOwnerQuest;  // Q14: the objective's owner quest, kept for the bytes (the PDB lists no such local); 472 B with it, 476 B reading it through the objective at each use
        if (QuestMenuUtils::IsValidForJournal(objInst))
        {
            if (pQuest && pQuest->data_ucQuestType == 6)
            {
                bHasMisc = true;
            }
            else
            {
                const BSTTuple<TESQuest*, uint32_t> kInstance = { pQuest, objInst.uiInstanceID };  // Q14: the quest and instance being checked for a repeat, kept for the bytes (the PDB lists no such local); 472 B with it, 509 B with a temporary at each use
                if (questInfoArray.Find(kInstance) == (uint32_t)-1)
                {
                    GenerateStandardQuest(&objInst);
                    questInfoArray.push_back(kInstance);
                }
            }
        }
    }
    if (bHasMisc)
        GenerateMiscQuest();
}
}   // namespace ns_PipboyQuestData_Populate
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c35640  game/interface/PipboyQuestData.cpp:647
namespace ns_PipboyQuestData_ProcessEvent_TESQuestEvent {
enum BSEventNotifyControl { Continue };
class TESQuest {
public:
  char header[20];
  unsigned formID;
  char state[56];
  unsigned instanceID;
  char questInfo[163];
  unsigned char questType;
};
namespace TESQuestEvent {
struct Event {
  int ChangeType;
  TESQuest *pQuest;
};
} // namespace TESQuestEvent
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyObject;
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
typedef BSTTuple<TESQuest *, unsigned __int64> QuestKey;
struct PipboyPrimitive {
  struct Methods {
    void *other[5];
    void (*MarkChanged)(PipboyPrimitive *);
  };
  Methods *methods;
  char state[16];
  union {
    bool active;
    unsigned value;
  };
};
class PipboyArray {
public:
  char header[24];
  PipboyObject **elements;
};

extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *, unsigned);
struct Arena : BSTObjectArenaScrapAlloc {
  BSTObjectArenaScrapAlloc *allocator() { return this; }
  struct Page {
    PipboyObject *data[32];
    Page *next;
  };
  Page *head, **tailLink, *last, *free;
  PipboyObject **back, **front;
  unsigned size;
  Arena()
      : head(0), tailLink(&head), last(0), free(0), back(0), front(0), size(0) {
  }
  void Grow() {
    Page *page = free;
    if (page)
      free = page->next;
    else
      page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(allocator(), sizeof(Page)));
    if (page) {
      page->next = 0;
      *tailLink = page;
      tailLink = &page->next;
      last = page;
    } else
      last = 0;
  }
  void Add(PipboyObject *value) {
    if (!last || back == last->data + 32) {
      Grow();
      back = reinterpret_cast<PipboyObject **>(last);
      if (!front)
        front = back;
    }
    ++size;
    new (back++) PipboyObject *(value);
  }
  ~Arena();
};
extern void BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_dtor(Arena *);
inline Arena::~Arena() { BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_dtor(this); }
extern void PipboyDataGroup_LockDataGroup(PipboyDataGroup *);
extern void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup *);
namespace PlayerCharacterQuestEvent {
struct Event;
}
class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
  PipboyObject *GetQuest(const QuestKey &);

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const TESQuestEvent::Event &,
               BSTEventSource<TESQuestEvent::Event> *);
};
extern QuestKey PipboyQuestData_MiscQuestKeySC;
extern BSFixedString PipboyQuestData_ActiveKeySC, PipboyQuestData_ObjectiveArrayKeySC, PipboyQuestData_FormIDKeySC, PipboyQuestData_InstanceKeySC;
extern PipboyPrimitive *PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject *, const BSFixedString &);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *, const BSFixedString &);
extern unsigned PipboyArray_GetSize(const PipboyArray *);
extern PipboyPrimitive *PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject *, const BSFixedString &);
struct QuestVisitor {
  const TESQuestEvent::Event &event;
};
extern void BSTObjectArena_ForEach_PipboyObject(Arena *, QuestVisitor &);
// src: PC_PDB_2019 0x140c35640
BSEventNotifyControl
PipboyQuestData::ProcessEvent(const TESQuestEvent::Event &arEvent,
                              BSTEventSource<TESQuestEvent::Event> *) {
  PipboyDataGroup_LockDataGroup(this);
  if (arEvent.ChangeType == ::TESQuestEvent::UpdateMiscQuestVisibility) {
    PipboyObject *quest = GetQuest(PipboyQuestData_MiscQuestKeySC);
    if (quest) {
      PipboyPrimitive *active = PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(quest, PipboyQuestData_ActiveKeySC);
      if (active->active != true) {
        active->active = true;
        active->methods->MarkChanged(active);
      }
    }
  } else {
    Arena updatedObjects;
    if (arEvent.pQuest && arEvent.pQuest->questType == 6) {
      PipboyObject *quest = GetQuest(PipboyQuestData_MiscQuestKeySC);
      if (quest) {
        PipboyArray *items = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(quest, PipboyQuestData_ObjectiveArrayKeySC);
        if (items)
          for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
            PipboyObject *item = items->elements[i];
            unsigned form = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(item, PipboyQuestData_FormIDKeySC)->value;
            PipboyPrimitive *inst = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(item, PipboyQuestData_InstanceKeySC);
            if (form == arEvent.pQuest->formID &&
                inst->value == arEvent.pQuest->instanceID) {
              updatedObjects.Add(item);
            }
          }
      }
    } else {
      QuestKey key = {arEvent.pQuest, arEvent.pQuest->instanceID};
      PipboyObject *quest = GetQuest(key);
      if (quest) {
        updatedObjects.Add(quest);
      }
    }
    QuestVisitor visitor = {arEvent};
    BSTObjectArena_ForEach_PipboyObject(&updatedObjects, visitor);
  }
  PipboyDataGroup_UnlockDataGroup(this);
  return Continue;
}
}   // namespace ns_PipboyQuestData_ProcessEvent_TESQuestEvent

// @f4 0x140c35950  game/interface/PipboyQuestData.cpp:329
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_GenerateMiscQuest {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace Json { class Value; }
class PipboyObject;
class PipboyArray;
class TESQuest;
class BGSQuestObjective;
extern const char str_empty; // empty string literal

// src: PC_PDB_2019 0x140c35950 (member layout)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE { SERIALIZATION_DATA_TYPE_UNKNOWN };
    PipboyValue(PipboyValue* parent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const = 0;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool changed);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    uint8_t unknown00e[2];
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (the value member and the constructor)
template<class StoredType>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(StoredType value, PipboyValue* parent)
        : PipboyValue(parent), Value(value) {}
    virtual ~PipboyPrimitiveValue() {}
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;

    StoredType Value;
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    static const BSFixedStringCS& QEmptyString();

    void* pData;
};

// The canonical empty fixed string, as the game's inline helper defines it. Our helper: the PDB has no
// function of this name.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(&str_empty);
    return empty;
}

// src: PDB 1.10.155 (the constructor, Serialize, GetType and AddMember)
class PipboyObject : public PipboyValue
{
public:
    PipboyObject(PipboyValue* parent);
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;
    template<class MemberType> PipboyPrimitiveValue<MemberType>& CreateMember(const BSFixedString& key, const MemberType& member);
    friend class PipboyQuestData;

private:
    void AddMember(const BSFixedString& key, PipboyValue* member);
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class PipboyArray : public PipboyValue
{
public:
    PipboyArray(PipboyValue* parent);
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;
    template<class ElementType> ElementType& CreateElement();

    uint8_t unknown018[0x60];
    bool bNewlyCreated;
    uint8_t unknown079[7];
};

// src: PDB 1.10.155 (the quest data member at 0xf0 and the size, 0x2f0)
class TESQuest
{
public:
    uint8_t unknown000[0xf0];
    QUEST_DATA data;
    uint8_t unknown0f8[0x2f0 - 0xf8];
};

// src: PDB 1.10.155 (the owner-quest member at 8)
class BGSQuestObjective
{
public:
    uint8_t unknown000[8];
    TESQuest* pOwnerQuest;
};

enum QUEST_OBJECTIVE_STATE { QUEST_OBJECTIVE_STATE_UNKNOWN };

// src: PC_PDB_2019 0x140c35950 (class layout)
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* QObjective() const { return pObjective; }
    unsigned int QInstanceID() const { return uiInstanceID; }
    TESQuest* QOwner() const { return pObjective->pOwnerQuest; }

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

// src: PDB 1.10.155 (IsValidForJournal)
class QuestMenuUtils
{
public:
    static bool IsValidForJournal(const BGSInstancedQuestObjective& objective);
};

// src: PDB 1.10.155 (GenerateCRC)
class BSCRC32
{
public:
    static void GenerateCRC(unsigned int& crc, const void* data, unsigned int size, unsigned int seed);
};

// src: PDB 1.10.155 (begin and end over the kit's allocator and base)
template<class ElementType, class ArrayAllocator>
class BSTArray : public ArrayAllocator, public BSTArrayBase
{
public:
    ElementType* begin() { if (!size) return nullptr; return static_cast<ElementType*>(ArrayAllocator::QBuffer()); }
    ElementType* end() { if (!size) return nullptr; return static_cast<ElementType*>(ArrayAllocator::QBuffer()) + size; }
};

// src: PDB 1.10.155 (the tuple template and its two members)
template<class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// Our helper: the PDB has no function of this name.
inline unsigned int HashKey(const BSTTuple<TESQuest*, unsigned __int64>& key)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
    return hash;
}

// Our stand-in: the PDB's is a template instance; only the table pointer at 0x20 and the two placeholder
// methods are modelled.
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};
    struct Entry
    {
        BSTTuple<TESQuest*, unsigned __int64> key;
        BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* value;
        Entry* next;
    };
    bool SetAt(Entry* table, unsigned int hash, const BSTTuple<TESQuest*, unsigned __int64>& key, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* const& value, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_BGSInstancedQuestObjective();

    uint8_t unknown000[0x20];
    Entry* pTable;
};

// src: PDB 1.10.155 (the virtual destructor)
class BSTHashMapBase
{
public:
    virtual ~BSTHashMapBase();
};

// Our stand-in: the PDB's is a template instance over the default scatter table.
template<class TMapKey, class TMapValue, class TTable>
class BSTHashMap : public BSTHashMapBase, public TTable
{
};

// src: PDB 1.10.155 (the objectives list at 0x7d8)
class PlayerCharacter
{
public:
    uint8_t unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
};


extern NiPointer<PlayerCharacter> pPlayer;
extern BSTTuple<TESQuest*, unsigned __int64> PipboyQuestData_MiscQuestKeySC;                 // PipboyQuestData::MiscQuestKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_TextKeySC;            // PipboyQuestData::TextKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_SWFFileKeySC;            // PipboyQuestData::SWFFileKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_FormIDKeySC;            // PipboyQuestData::FormIDKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_InstanceKeySC;            // PipboyQuestData::InstanceKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_ActiveKeySC;            // PipboyQuestData::ActiveKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_EnableKeySC;            // PipboyQuestData::EnableKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_TypeKeySC;            // PipboyQuestData::TypeKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;            // PipboyQuestData::ObjectiveArrayKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_SortValKeySC;            // PipboyQuestData::SortValKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_DescriptionKeySC;            // PipboyQuestData::DescriptionKeySC, src: PC_PDB_2019 (static member)
extern const char* sMiscQuestName_uValue_str;
extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
void atexit_BSFixedStringCS_QEmptyString_empty();

// The empty-string accessor, written out as the compiler generates its first-use
// construction (guard, construction, exit registration), because the ordinary
// function-local static form does not bind here.
// src: PDB 1.10.155 (BSFixedStringCS::QEmptyString)
inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(&str_empty);
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}

// src: PC_PDB_2019 0x140c35950 (class layout)
class PipboyQuestData
{
public:
    PipboyObject* GenerateMiscQuest();

private:
    void AddObjectiveToQuest(const BGSInstancedQuestObjective& objective, PipboyArray* objectives);

    uint8_t unknown000[0xa8];
    unsigned int uiSortIndex;
    uint8_t unknown0ac[4];
    PipboyArray& rQuestArray;
    BSTHashMap<BSTTuple<TESQuest*, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>*, BSTScatterTableKernel> ObjectivesByQuest;
};

// src: PC_PDB_2019 0x140c35950
PipboyObject* PipboyQuestData::GenerateMiscQuest()
{
    void* storage = MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>), 0, false);
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* questObjectives = storage ? new (storage) BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>() : nullptr;

    unsigned int hash = HashKey(PipboyQuestData_MiscQuestKeySC);
    {
        BSTScatterTableKernel::NoOpPreviousValueFunctor functor;
        while (!ObjectivesByQuest.SetAt(ObjectivesByQuest.pTable, hash, PipboyQuestData_MiscQuestKeySC, questObjectives, functor))
            ObjectivesByQuest.BSTScatterTableBase_Rehash_BGSInstancedQuestObjective();
    }

    PipboyObject* object = &rQuestArray.CreateElement<PipboyObject>();
    object->CreateMember<BSFixedStringCS>(PipboyQuestData_TextKeySC, BSFixedStringCS(sMiscQuestName_uValue_str));
    object->CreateMember<BSFixedString>(PipboyQuestData_SWFFileKeySC, BSShaderDataEmptyPath());
    // Each primitive is placement-constructed in its allocation only when one succeeded.
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0, object) : nullptr;
        object->AddMember(PipboyQuestData_FormIDKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0, object) : nullptr;
        object->AddMember(PipboyQuestData_InstanceKeySC, value);
    }
    {
        PipboyPrimitiveValue<bool>* value = (PipboyPrimitiveValue<bool>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<bool>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<bool>(false, object) : nullptr;
        object->AddMember(PipboyQuestData_ActiveKeySC, value);
    }
    {
        PipboyPrimitiveValue<bool>* value = (PipboyPrimitiveValue<bool>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<bool>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<bool>(true, object) : nullptr;
        object->AddMember(PipboyQuestData_EnableKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(6, object) : nullptr;
        object->AddMember(PipboyQuestData_TypeKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0xffffffff, object) : nullptr;
        object->AddMember(PipboyQuestData_SortValKeySC, value);
    }
    object->CreateMember<BSFixedStringCS>(PipboyQuestData_DescriptionKeySC, BSFixedStringCS::QEmptyString());
    void* arrayStorage = MemoryManager::Instance().Allocate(sizeof(PipboyArray), 0, false);
    PipboyArray* objectivesArray = arrayStorage ? new (arrayStorage) PipboyArray(object) : nullptr;
    object->AddMember(PipboyQuestData_ObjectiveArrayKeySC, objectivesArray);

    for (BGSInstancedQuestObjective* it = pPlayer->listObjectives.begin(); it != pPlayer->listObjectives.end(); ++it)
    {
        BGSInstancedQuestObjective objective = *it;
        if (QuestMenuUtils::IsValidForJournal(objective))
        {
            TESQuest* quest = objective.QOwner();
            if ((!quest && objective.QInstanceID() == 0) || quest->data.ucQuestType == 6)
                AddObjectiveToQuest(objective, objectivesArray);
        }
    }

    return object;
}
}   // namespace ns_PipboyQuestData_GenerateMiscQuest
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c36de0  game/interface/PipboyQuestData.cpp:204
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_RemoveQuest {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
void GenerateCRC(unsigned int& auiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiStart);
}

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& a, const T2& b) : First(a), Second(b) {}
    BSTTuple(const BSTTuple& r) : First(r.First), Second(r.Second) {}
    bool operator==(const BSTTuple& r) const { return First == r.First && Second == r.Second; }

    T1 First;
    T2 Second;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& left, const BSFixedString& right) { return left.pData == right.pData; }
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};

template <class T1, class T2>
struct BSTScatterTableDefaultHashPolicy<BSTTuple<T1, T2> > {
    static bool Equal(const BSTTuple<T1, T2>& left, const BSTTuple<T1, T2>& right) { return left == right; }
    static unsigned int Hash(const BSTTuple<T1, T2>& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int BucketAlignment>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hasher {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = table + (hash & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (Traits::Hasher::Equal(entry->Key, key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    struct AlwaysMatchExtractValueFunctor {
        Value* pValueStore;
    };

    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key,
                             AlwaysMatchExtractValueFunctor& extractValue)
    {
        bool removed = false;
        if (table) {
            Entry* entry = table + (hash & (uiSize - 1));
            if (entry->pNext) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->Key, key)) {
                        Entry* next = entry->pNext;
                        *extractValue.pValueStore = entry->Value;
                        if (next == pTerminator) {
                            if (previous)
                                previous->pNext = pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->pNext = 0;
                        }
                        ++uiFree;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->pNext;
                } while (entry != pTerminator);
            }
        }
        return removed;
    }

    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        const typename Kernel::Entry* entry = Kernel::GetAt(pTable, hash, key);
        if (!entry)
            return false;
        value = entry->Value;
        return true;
    }
    typename Kernel::Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef K Key;
    typedef V Value;
};

template <class K, class V, class Table>
struct BSTHashMapTraits {
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType {
public:
    typedef typename Traits::TableType TableType;
    typedef typename TableType::Key Key;
    typedef typename TableType::Value Value;

    bool RemoveAt(const Key& key, Value& value)
    {
        unsigned int hash = TableType::Hasher::Hash(key);
        typename TableType::AlwaysMatchExtractValueFunctor extractValue = {&value};
        return this->ConditionalRemoveAt(this->pTable, hash, key, extractValue);
    }

    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {};

class BGSInstancedQuestObjective;

template <>
class BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T uiUnknown18;  // meaning unknown
};

class PipboyObject : public PipboyValue {
public:
    // @f4-second-body 0x140b8acf0
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = 0;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;   // 18
};


class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    void RemoveElement(unsigned int auiIndex);

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;   // 18
};





struct QUEST_DATA {
    float fUnknown00;  // meaning unknown
    uint16_t uiUnknown04;  // meaning unknown
    uint8_t uiUnknown06;  // meaning unknown
    uint8_t uiUnknown07;  // meaning unknown
};

class TESGlobal;
template <class T, int N> class BSTSmallArray;

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class BGSQuestObjective {
public:
    BGSLocalizedString strDisplayText;
    TESQuest* pOwnerQuest;
};

class BGSInstancedQuestObjective {
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
};

extern BSFixedString PipboyQuestData_FormIDKeySC;
extern BSFixedString PipboyQuestData_InstanceKeySC;
extern BSTTuple<TESQuest*, unsigned __int64> PipboyQuestData_MiscQuestKeySC;

struct PipboyValueChangedEvent;
namespace PlayerCharacterQuestEvent { struct Event; }
namespace TESQuestEvent { struct Event; }

class BSCriticalSection {
public:
    RTL_CRITICAL_SECTION uiUnknown00;  // meaning unknown
};


class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
public:
    unsigned int uiSortIndex;
    PipboyArray& rQuestArray;
    BSTHashMap<BSTTuple<TESQuest*, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>*,
        BSTDefaultScatterTable> ObjectivesByQuest;

private:
    void RemoveQuest(const BGSInstancedQuestObjective* apQuestObjective);
    // @f4-second-body 0x140c38180
    static BSTTuple<TESQuest*, unsigned __int64> GetQuestKey(const BGSInstancedQuestObjective* apQuestObjective)
    {
        return (apQuestObjective && apQuestObjective->pObjective->pOwnerQuest && apQuestObjective->pObjective->pOwnerQuest->data.uiUnknown07 == 6)
                   ? PipboyQuestData_MiscQuestKeySC
                   : BSTTuple<TESQuest*, unsigned __int64>(apQuestObjective->pObjective->pOwnerQuest, apQuestObjective->uiInstanceID);
    }
};

// src: PC_PDB_2019 0x140c36de0
void PipboyQuestData::RemoveQuest(const BGSInstancedQuestObjective* apQuestObjective)
{
    const TESQuest* pQuest = apQuestObjective->pObjective->pOwnerQuest;
    // Miscellaneous objectives share a Pip-Boy quest entry.
    const bool bMisc = pQuest && pQuest->data.uiUnknown07 == 6;
    const unsigned int uiQuestID = bMisc ? 0 : pQuest->GetFormID();
    const unsigned int uiInstanceID = bMisc ? 0 : apQuestObjective->uiInstanceID;
    for (unsigned int i = 0; i < rQuestArray.GetSize(); ++i) {
        PipboyObject* pEntry = static_cast<PipboyObject*>(static_cast<PipboyValue**>(rQuestArray.Elements.data)[i]);
        const unsigned int uiEntryQuestID = pEntry->GetPrimitiveMember<unsigned int>(PipboyQuestData_FormIDKeySC)->uiUnknown18;
        const unsigned int uiEntryInstanceID = pEntry->GetPrimitiveMember<unsigned int>(PipboyQuestData_InstanceKeySC)->uiUnknown18;
        if (uiQuestID == uiEntryQuestID && uiInstanceID == uiEntryInstanceID)
            rQuestArray.RemoveElement(i);
    }

    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* pObjectives;
    if (ObjectivesByQuest.RemoveAt(GetQuestKey(apQuestObjective), pObjectives))
        delete pObjectives;
}
}   // namespace ns_PipboyQuestData_RemoveQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c37140  game/interface/PipboyQuestData.cpp:419
namespace ns_PipboyQuestData_AddObjectiveToQuest {

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
  bool empty() const { return size == 0; }
  bool IsInArray(T item) const {
    Iterator it = begin();
    Iterator last = end();
    for (; it.value != last.value; it.advance()) {
      if (*it.value == item)
        return true;
    }
    return false;
  }
};

class BGSQuestObjective;
typedef BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>
    ObjectiveArena;

class TESQuest {
public:
  char questState[0xf7];
  unsigned char ucQuestType;
  void GetObjectiveORBlock(ObjectiveArena &arArray,
                           BGSQuestObjective *apObjective);
};
class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned int uiInstanceID;
  unsigned int eInstanceState;
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(A a, B b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &k) : first(k.first), second(k.second) {}
  bool operator==(const BSTTuple &k) const {
    return first == k.first && second == k.second;
  }
};
typedef BSTTuple<TESQuest *, unsigned __int64> QuestKey;
extern const QuestKey PipboyQuestData_MiscQuestKeySC;
extern const unsigned __int64 PipboyQuestData_ObjectiveOrKeySC;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, const void *__restrict apData,
                 unsigned int aiByteCount, unsigned int aInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
}
static inline void Hash(unsigned &h, const QuestKey &k) {
  BSCRC32::GenerateCRC(h, &k, sizeof(k), 0);
}
static inline void Hash(unsigned &h, const unsigned __int64 &k) {
  BSCRC32::GenerateCRC(h, k, 0);
}
template <class K, class V> class ScatterMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *allocatorPolicy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(const K &key, V &out) const {
    Entry *found = 0;
    unsigned hash;
    Hash(hash, key);
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && !(entry->key == key)) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};

class ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BGSInstancedQuestObjective *Data() {
    return static_cast<BGSInstancedQuestObjective *>(data);
  }
  BGSInstancedQuestObjective &operator[](unsigned i) { return Data()[i]; }
  void Insert(unsigned index, const BGSInstancedQuestObjective &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (InsertUninitialized(functor, data, capacity, index,
                            sizeof(BGSInstancedQuestObjective)))
      new (&(*this)[index]) BGSInstancedQuestObjective(item);
  }
};

class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
  void SetValue(T newValue) {
    if (value != newValue) {
      value = newValue;
      ValueChanged();
    }
  }
};
class PipboyObject : public PipboyValue {
public:
  PipboyObject(PipboyValue *apParent);
  ScatterMap<unsigned __int64, PipboyPrimitiveValue<bool> *> members;
  char addedAndRemoved[0x98 - 0x48];
};
class PipboyArray : public PipboyValue {
  friend class PipboyQuestData;
  void InsertElement(PipboyValue *apElement, int aiIndex);
};

class PipboyQuestData {
  char dataGroup[0xa8];
  unsigned uiSortIndex;
  PipboyArray &rQuestArray;
  ScatterMap<QuestKey, ObjectiveArray *> ObjectivesByQuest;
  void AddObjectiveToQuest(const BGSInstancedQuestObjective &arQuestObjective,
                           PipboyArray *apObjectiveDataArray);
  void SetObjectiveToPipboyData(
      const BGSInstancedQuestObjective &arQuestObjective,
      PipboyObject &arObjectiveStructure, bool abIsOrObjective);
  PipboyObject *GetQuest(const QuestKey &arQuestKey);
  PipboyObject *GetObjective(const BGSInstancedQuestObjective *apQuestObjective,
                             PipboyObject *apQuestStructure);
  static QuestKey Key(const BGSInstancedQuestObjective *objective) {
    return objective && objective->pObjective->pOwnerQuest &&
                   objective->pObjective->pOwnerQuest->ucQuestType == 6
               ? PipboyQuestData_MiscQuestKeySC
               : QuestKey(objective->pObjective->pOwnerQuest,
                          objective->uiInstanceID);
  }
};

// True when the two objectives belong to one OR block; an empty block is
// looked up again from the other objective's side.
static inline bool IsInSameORBlock(const ObjectiveArena &addedObjectiveOrBlock,
                                   BGSQuestObjective *current,
                                   BGSQuestObjective *objective) {
  if (addedObjectiveOrBlock.empty()) {
    ObjectiveArena currentObjectiveOrBlock;
    current->pOwnerQuest->GetObjectiveORBlock(currentObjectiveOrBlock, current);
    return currentObjectiveOrBlock.IsInArray(objective);
  }
  return addedObjectiveOrBlock.IsInArray(current);
}

// src: PC_PDB_2019 0x140c37140
void PipboyQuestData::AddObjectiveToQuest(
    const BGSInstancedQuestObjective &arQuestObjective,
    PipboyArray *apObjectiveDataArray) {
  ObjectiveArray *objectives = 0;
  QuestKey key(Key(&arQuestObjective));
  ObjectivesByQuest.Get(key, objectives);
  BGSQuestObjective *objective = arQuestObjective.pObjective;
  unsigned insertIndex = objectives->size;
  TESQuest *quest = objective->pOwnerQuest;
  ObjectiveArena addedObjectiveOrBlock;
  quest->GetObjectiveORBlock(addedObjectiveOrBlock,
                             arQuestObjective.pObjective);
  for (unsigned i = 0; i < objectives->size; ++i) {
    BGSQuestObjective *current = (*objectives)[i].pObjective;
    if (IsInSameORBlock(addedObjectiveOrBlock, current, objective)) {
      if (objective->usIndex <= current->usIndex) {
        insertIndex = i;
        break;
      }
      insertIndex = i + 1;
    }
  }
  void *storage = MemoryManager::Instance().Allocate(sizeof(PipboyObject), 0, false);
  PipboyObject *objectiveData =
      storage ? new (storage) PipboyObject(apObjectiveDataArray) : 0;
  apObjectiveDataArray->InsertElement(objectiveData, insertIndex);
  objectives->Insert(insertIndex, arQuestObjective);
  bool isOrObjective = false;
  if (insertIndex != 0)
    isOrObjective = addedObjectiveOrBlock.IsInArray(
        (*objectives)[insertIndex - 1].pObjective);
  SetObjectiveToPipboyData(arQuestObjective, *objectiveData, isOrObjective);
  if (!isOrObjective && insertIndex != objectives->size - 1) {
    BGSInstancedQuestObjective *items = objectives->Data();
    BGSInstancedQuestObjective nextObjectiveInstance = items[insertIndex + 1];
    QuestKey nextKey(Key(&arQuestObjective));
    PipboyObject *nextObjective =
        GetObjective(&nextObjectiveInstance, GetQuest(nextKey));
    if (nextObjective) {
      PipboyPrimitiveValue<bool> *orValue = 0;
      nextObjective->members.Get(PipboyQuestData_ObjectiveOrKeySC, orValue);
      if (orValue)
        orValue->SetValue(true);
    }
  }
}
}   // namespace ns_PipboyQuestData_AddObjectiveToQuest

// @f4 0x140c37790  game/interface/PipboyQuestData.cpp:509
namespace ns_PipboyQuestData_SetObjectiveToPipboyData {
// src: PC_PDB_2019 0x140c37790

class MemoryManager {
protected:
    static void UpdateInitState(char* apInit, unsigned int* apState);
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern "C" {
    extern char MemoryManager_Instance_cbuffer;
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

class BSFixedStringCS {
public:
    const char* pData;
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
};

template <typename CharT>
class DynamicMemoryManagementPol {
public:
    void Deallocate(CharT* apBuffer) {
        if (apBuffer) {
            MemoryManager::GetSingleton()->Deallocate(apBuffer, false);
        }
    }
};

template <typename CharT, int Size, template <typename> class AllocPolicy>
class BSStringT : public AllocPolicy<CharT> {
public:
    CharT* pString;
    uint16_t usLength;
    uint16_t usMaxLength;

    BSStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}
    ~BSStringT() {
        this->Deallocate(pString);
    }
    const CharT* Get() const {
        return pString ? pString : "";
    }
};


class TESQuest {
public:
    uint64_t pad00;
    uint64_t pad08;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint64_t pad18[7];
    uint32_t uiCurrentInstanceID;
    uint32_t pad54;
    uint64_t pad58[19];
    QUEST_DATA data;

    bool GetActive() const;
};


namespace nsQuestMenuUtils {
// src: PC_PDB_2019 0x140c37790
class GetQuestTargetInfoFunctor {
public:
    QuestTargetArray& rActiveTargets;
    bool bFound;
    int iFormId;

    explicit GetQuestTargetInfoFunctor(QuestTargetArray& arTargets)
        : rActiveTargets(arTargets), bFound(false), iFormId(0) {}
};
}

class BGSQuestObjective {
public:
    void* strDisplayText;
    TESQuest* pOwnerQuest;

    template <typename Functor>
    void VisitTargets(Functor& arFunctor);
};

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

// src: PC_PDB_2019 0x140c37790
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective* pObjective;
    uint32_t uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;

    void GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol>& arText) const;
};

class PlayerCharacter {
public:
    bool GetQuestTargetArray(TESQuest* const& arQuest, QuestTargetArray*& arpArray);
};

// src: PC_PDB_2019 0x140c37790
class PipboyValue {
public:
    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;

    explicit PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;

    PipboyPrimitiveValue(const T& arValue, uint64_t auiParent)
        : PipboyValue(auiParent), Value(arValue) {}
    virtual ~PipboyPrimitiveValue() {}
};

// src: PC_PDB_2019 0x140c37790
class PipboyObject : public PipboyValue {
private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
public:
    template <typename T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue) {
        PipboyPrimitiveValue<T>* pVal = new PipboyPrimitiveValue<T>(arValue, reinterpret_cast<uint64_t>(this));
        AddMember(arName, pVal);
        return *pVal;
    }
};

template <>
PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject::CreateMember<BSFixedStringCS>(
    const BSFixedString& arName, const BSFixedStringCS& arValue);

extern "C" {
    extern const BSFixedString PipboyQuestData_TextKeySC;
    extern const BSFixedString PipboyQuestData_FormIDKeySC;
    extern const BSFixedString PipboyQuestData_InstanceKeySC;
    extern const BSFixedString PipboyQuestData_ActiveKeySC;
    extern const BSFixedString PipboyQuestData_EnableKeySC;
    extern const BSFixedString PipboyQuestData_CompleteKeySC;
    extern const BSFixedString PipboyQuestData_TargetIDKeySC;
    extern const BSFixedString PipboyQuestData_FailedKeySC;
    extern const BSFixedString PipboyQuestData_ObjectiveOrKeySC;
    extern PlayerCharacter* pPlayer_2;
}

static inline bool IsMiscObjective(const BGSInstancedQuestObjective* apObjective) {
    return apObjective &&
           apObjective->pObjective->pOwnerQuest &&
           apObjective->pObjective->pOwnerQuest->data.ucQuestType == 6;
}

// src: PC_PDB_2019 0x140c37790
class PipboyQuestData {
private:
    void SetObjectiveToPipboyData(
        const BGSInstancedQuestObjective& arQuestObjective,
        PipboyObject& arObjectiveStructure,
        bool abIsOrObjective);
};

void PipboyQuestData::SetObjectiveToPipboyData(
    const BGSInstancedQuestObjective& arQuestObjective,
    PipboyObject& arObjectiveStructure,
    bool abIsOrObjective)
{
    bool bIsMisc = IsMiscObjective(&arQuestObjective);

    BSStringT<char, -1, DynamicMemoryManagementPol> objectivetext;
    arQuestObjective.GetDisplayText(objectivetext);
    arObjectiveStructure.CreateMember<BSFixedStringCS>(PipboyQuestData_TextKeySC, BSFixedStringCS(objectivetext.Get()));

    bool bEnabled =
        (arQuestObjective.eInstanceState != QOS_COMPLETED &&
         arQuestObjective.eInstanceState != QOS_COMPLETED_DISPLAYED &&
         arQuestObjective.pObjective->pOwnerQuest != nullptr &&
         !(static_cast<bool>((arQuestObjective.pObjective->pOwnerQuest->data.usFlags & 2) != 0)) &&
         ((static_cast<uint8_t>(arQuestObjective.pObjective->pOwnerQuest->data.usFlags) & 1) != 0));
    arObjectiveStructure.CreateMember<bool>(PipboyQuestData_EnableKeySC, bEnabled);

    bool bFailed =
        (arQuestObjective.eInstanceState == QOS_FAILED ||
         arQuestObjective.eInstanceState == QOS_FAILED_DISPLAYED);
    arObjectiveStructure.CreateMember<bool>(PipboyQuestData_FailedKeySC, bFailed);

    bool bCompleted =
        (arQuestObjective.eInstanceState == QOS_COMPLETED ||
         arQuestObjective.eInstanceState == QOS_COMPLETED_DISPLAYED);
    arObjectiveStructure.CreateMember<bool>(PipboyQuestData_CompleteKeySC, bCompleted);

    arObjectiveStructure.CreateMember<bool>(PipboyQuestData_ObjectiveOrKeySC, abIsOrObjective);

    if (bIsMisc) {
        TESQuest* pQuest = arQuestObjective.pObjective->pOwnerQuest;
        bool bActive =
            pQuest->GetActive() &&
            arQuestObjective.pObjective->pOwnerQuest->uiCurrentInstanceID == arQuestObjective.uiInstanceID;
        arObjectiveStructure.CreateMember<bool>(PipboyQuestData_ActiveKeySC, bActive);
        uint32_t uiFormID = arQuestObjective.pObjective->pOwnerQuest->uiFormID;
        arObjectiveStructure.CreateMember<uint32_t>(PipboyQuestData_FormIDKeySC, uiFormID);
        uint32_t uiInstID = arQuestObjective.uiInstanceID;
        arObjectiveStructure.CreateMember<uint32_t>(PipboyQuestData_InstanceKeySC, uiInstID);
    }

    if (arQuestObjective.eInstanceState < QOS_COMPLETED ||
        arQuestObjective.eInstanceState > QOS_FAILED_DISPLAYED)
    {
        QuestTargetArray* pTargets = nullptr;
        TESQuest* pQuest = arQuestObjective.pObjective->pOwnerQuest;
        pPlayer_2->GetQuestTargetArray(pQuest, pTargets);
        if (pTargets) {
            nsQuestMenuUtils::GetQuestTargetInfoFunctor functor(*pTargets);
            arQuestObjective.pObjective->VisitTargets(functor);
            if (functor.bFound) {
                arObjectiveStructure.CreateMember<int>(PipboyQuestData_TargetIDKeySC, functor.iFormId);
            }
        }
    }
}
}   // namespace ns_PipboyQuestData_SetObjectiveToPipboyData

// @f4 0x140c37cc0  game/interface/PipboyQuestData.cpp:542
namespace ns_PipboyQuestData_UpdateObjective {
extern void BSCRC32_GenerateCRC_uint64(unsigned &result, unsigned __int64 key, unsigned seed);

template <class Value> struct PropertyIndex {
    struct Entry {
        BSFixedString key;
        Value value;
        Entry *next;
    };
    unsigned long long tableStorage;
    unsigned allocation;
    unsigned capacity;
    unsigned freeCount;
    unsigned freePosition;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    __forceinline Entry *locate(const BSFixedString &key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = entries + (size_t(capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool find(const BSFixedString &key, Value &result) const {
        Entry *found = locate(key);
        bool present = found != 0;
        if (present)
            result = found->value;
        return present;
    }
};

struct JsonValue;
struct BinarySerializer;
class PipboyValue {
public:
    // The base constructor takes the parent address as an unsigned 64-bit value.
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame();
    virtual void Serialize(JsonValue *);
    virtual void SerializeChanges(BinarySerializer *, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue *parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(PipboyValue *owner, const T &initial)
        : PipboyValue(reinterpret_cast<unsigned __int64>(owner)), value(initial) {}
    T value;
    void set(T replacement) {
        if (value != replacement) {
            value = replacement;
            ValueChanged();
        }
    }
};

class PipboyObject : public PipboyValue {
public:
    PropertyIndex<PipboyValue *> fields;
    template <class T> __forceinline T *get(const BSFixedString &name) const {
        PipboyValue *property = 0;
        fields.find(name, property);
        return static_cast<T *>(property);
    }
};

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority, ucQuestType;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(usFlags >> bit) & 1) != 0; }
};
class TESQuest {
public:
    char questForm[0x50];
    unsigned uiCurrentInstanceID;
    char questRecords[0x9c];
    QUEST_DATA data;
};
class BGSQuestObjective {
public:
    BSFixedString displayText;
    TESQuest *pOwningQuest;
};
enum QUEST_OBJECTIVE_STATE { Undisplayed, Displayed, Completed, CompletedDisplayed, Failed, FailedDisplayed };
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective *pObjective;
    unsigned uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
    TESQuest *GetQuest() const { return pObjective->pOwningQuest; }
    // Both state tests produce a full-width result before the one-byte property update.
    unsigned IsCompleted() const { return eInstanceState == Completed || eInstanceState == CompletedDisplayed; }
    unsigned IsFailed() const { return eInstanceState == Failed || eInstanceState == FailedDisplayed; }
};
class PlayerCharacter;
namespace nsQuestMenuUtils {
struct GetQuestTargetInfoFunctor {
    QuestTargetArray &rActiveTargets;
    bool bFound;
    int iFormId;
};
} // namespace nsQuestMenuUtils
using nsQuestMenuUtils::GetQuestTargetInfoFunctor;
extern PlayerCharacter *pPlayer_2;
extern BSFixedString PipboyQuestData_TextKeySC, PipboyQuestData_EnableKeySC, PipboyQuestData_FailedKeySC, PipboyQuestData_CompleteKeySC, PipboyQuestData_ActiveKeySC, PipboyQuestData_TargetIDKeySC;
extern const char str_empty[];
struct ObjectiveText {
    char *data;
    unsigned short size, capacity;
    ObjectiveText() : data(0), size(0), capacity(0) {}
    ~ObjectiveText() {
        if (char *s = data)
            MemoryManager::Instance().Deallocate(s, false);
    }
};
// GetDisplayText fills the dynamic string buffer by reference.
extern void BGSInstancedQuestObjective_GetDisplayText(const BGSInstancedQuestObjective *, ObjectiveText &);
class BSFixedStringCS {
public:
    BSStringPool::Entry *pData;

    BSFixedStringCS &operator=(const BSFixedStringCS &);
};
// Construction returns the string address used for comparison and destruction.
extern BSFixedStringCS *BSFixedStringCS_ctor_char(BSFixedStringCS *, const char *);
extern void BSFixedStringCS_dtor(BSFixedStringCS *);
extern bool TESQuest_GetActive(const TESQuest *);
extern bool PlayerCharacter_GetQuestTargetArray(PlayerCharacter *, TESQuest *const &, QuestTargetArray *&);
// VisitTargets takes the objective and a mutable visitor.
extern void BGSQuestObjective_VisitTargets_nsQuestMenuUtils(BGSQuestObjective *, GetQuestTargetInfoFunctor &);
extern PipboyPrimitiveValue<bool> *PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData(PipboyObject *, const BSFixedString &);
extern PipboyPrimitiveValue<int> *PipboyObject_GetMember_PipboyPrimitiveValue_int(PipboyObject *, const BSFixedString &);
extern void PipboyObject_AddMember(PipboyObject *, const BSFixedString &, PipboyValue *);
extern void PipboyObject_RemoveMember(PipboyObject *, const BSFixedString &);
static __forceinline void SetTarget(PipboyObject &object, const int &value) {
    PipboyPrimitiveValue<int> *existing = PipboyObject_GetMember_PipboyPrimitiveValue_int(&object, PipboyQuestData_TargetIDKeySC);
    if (!existing) {
        void *mem = MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<int>), 0, false);
        PipboyPrimitiveValue<int> *n = mem ? new (mem) PipboyPrimitiveValue<int>(&object, value) : 0;
        PipboyObject_AddMember(&object, PipboyQuestData_TargetIDKeySC, n);
    } else {
        existing->set(value);
    }
}
class PipboyQuestData {
    void UpdateObjective(const BGSInstancedQuestObjective &, PipboyObject &);
};
// src: PC_PDB_2019 0x140c37cc0
void PipboyQuestData::UpdateObjective(const BGSInstancedQuestObjective &arQuestObjective,
                                      PipboyObject &arObjectiveStructure) {
    bool miscellaneous =
        &arQuestObjective && arQuestObjective.GetQuest() && arQuestObjective.GetQuest()->data.ucQuestType == 6;
    ObjectiveText objectivetext;
    BGSInstancedQuestObjective_GetDisplayText(&arQuestObjective, objectivetext);
    {
        const char *text = objectivetext.data ? objectivetext.data : str_empty;
        PipboyPrimitiveValue<BSFixedStringCS> *member =
            arObjectiveStructure.get<PipboyPrimitiveValue<BSFixedStringCS>>(PipboyQuestData_TextKeySC);
        BSFixedStringCS temp;
        BSFixedStringCS &string = *BSFixedStringCS_ctor_char(&temp, text);
        if (member->value.pData != string.pData) {
            member->value = string;
            member->ValueChanged();
        }
        BSFixedStringCS_dtor(&string);
    }
    bool pending = !arQuestObjective.IsCompleted() && arQuestObjective.GetQuest() &&
                   !arQuestObjective.GetQuest()->data.HasFlag(1);
    arObjectiveStructure.get<PipboyPrimitiveValue<bool>>(PipboyQuestData_EnableKeySC)->set(pending);
    const unsigned failed = arQuestObjective.IsFailed();
    arObjectiveStructure.get<PipboyPrimitiveValue<unsigned char>>(PipboyQuestData_FailedKeySC)
        ->set(static_cast<unsigned char>(failed));
    const unsigned completed = arQuestObjective.IsCompleted();
    arObjectiveStructure.get<PipboyPrimitiveValue<unsigned char>>(PipboyQuestData_CompleteKeySC)
        ->set(static_cast<unsigned char>(completed));
    if (miscellaneous) {
        bool active = TESQuest_GetActive(arQuestObjective.GetQuest()) &&
                      arQuestObjective.GetQuest()->uiCurrentInstanceID == arQuestObjective.uiInstanceID;
        PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData(&arObjectiveStructure, PipboyQuestData_ActiveKeySC)->set(active);
    }
    if (arQuestObjective.eInstanceState < Completed || arQuestObjective.eInstanceState > FailedDisplayed) {
        QuestTargetArray *targets = 0;
        TESQuest *quest = arQuestObjective.GetQuest();
        PlayerCharacter_GetQuestTargetArray(pPlayer_2, quest, targets);
        if (targets) {
            GetQuestTargetInfoFunctor info = {*targets, false, 0};
            BGSQuestObjective_VisitTargets_nsQuestMenuUtils(arQuestObjective.pObjective, info);
            if (info.bFound) {
                SetTarget(arObjectiveStructure, info.iFormId);
                return;
            }
        }
    }
    PipboyObject_RemoveMember(&arObjectiveStructure, PipboyQuestData_TargetIDKeySC);
}
}   // namespace ns_PipboyQuestData_UpdateObjective

// @f4 0x140c38370  game/interface/PipboyQuestData.cpp:696
namespace ns_PipboyQuestData_lambda_29be46f5_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t PipboyQuestData_ActiveKeySC;
extern uint64_t PipboyQuestData_EnableKeySC;
extern uint64_t PipboyQuestData_DescriptionKeySC;

class BSFixedStringCS {
public:
    const char* data;

    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
};

struct BSString;
struct TESQuest;
struct PipboyObject;
struct PipboyBoolValue;
struct PipboyStringValue;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
void MemoryManager_Deallocate(char* buffer, void* ptr, bool aligned);
bool TESQuest_GetActive(const TESQuest* quest);
void TESQuest_GetCurrentJournalText(const TESQuest* quest, BSString* outText);
PipboyStringValue* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(PipboyObject* object, const uint64_t* memberName);
PipboyBoolValue* PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject* object, const uint64_t* memberName);

inline void DeallocateMemory(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}

struct BSString {
    char* text;
    uint16_t length;
    uint16_t capacity;

    BSString() : text(0), length(0), capacity(0) {}

    ~BSString() {
        if (text) {
            DeallocateMemory(text);
        }
    }

    const char* c_str() const {
        return text ? text : "";
    }
};

struct TESQuest {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName_StringData_pData;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile_pData;
    uint32_t data_fQuestDelayTime;
    uint16_t flags;
    uint8_t data_ucPriority;
    uint8_t questType;

    bool IsCompleted() const {
        return (static_cast<uint8_t>(flags >> 1) & 1) != 0;
    }
};

struct PipboyValueBase {
    virtual void VFunc0() = 0;
    virtual void VFunc1() = 0;
    virtual void VFunc2() = 0;
    virtual void VFunc3() = 0;
    virtual void VFunc4() = 0;
    virtual void NotifyChanged() = 0;
    uint64_t unk08;
    uint64_t unk10;
};

struct PipboyBoolValue : PipboyValueBase {
    bool value;

    void SetValue(bool newValue) {
        if (value != newValue) {
            value = newValue;
            NotifyChanged();
        }
    }
};

struct PipboyStringValue : PipboyValueBase {
    BSFixedStringCS value;

    void SetValue(BSFixedStringCS newValue) {
        if (value.data != newValue.data) {
            value = newValue;
            NotifyChanged();
        }
    }
};

struct PipboyObject {
    void SetMemberValue(const uint64_t& name, bool value) {
        PipboyBoolValue* member = PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(this, &name);
        member->SetValue(value);
    }

    void SetMemberValue(const uint64_t& name, const BSFixedStringCS& value) {
        PipboyStringValue* member = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(this, &name);
        member->SetValue(value);
    }
};

struct QuestUpdateEvent {
    int32_t eventType;
    uint32_t pad04;
    const TESQuest* quest;
};

struct QuestUpdateClosure {
    const QuestUpdateEvent* event;
};

int32_t PipboyQuestData_lambda_29be46f5_operator_call(const QuestUpdateClosure* self, PipboyObject* apUpdatedObject) {
    const QuestUpdateEvent* event = self->event;
    switch (event->eventType) {
    case bnet::EventLogType::GameStart: {
        bool active = TESQuest_GetActive(event->quest);
        apUpdatedObject->SetMemberValue(PipboyQuestData_ActiveKeySC, active);
        break;
    }
    case bnet::EventLogType::GameStop:
        if (event->quest->IsCompleted()) {
            apUpdatedObject->SetMemberValue(PipboyQuestData_EnableKeySC, false);
        }
        break;
    case bnet::EventLogType::UserLogin: {
        const TESQuest* quest = event->quest;
        if (quest && quest->questType == 6) {
            break;
        }
        BSString strquestDesc;
        TESQuest_GetCurrentJournalText(quest, &strquestDesc);
        PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(apUpdatedObject, &PipboyQuestData_DescriptionKeySC)->SetValue(BSFixedStringCS(strquestDesc.c_str()));
        break;
    }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyQuestData_lambda_29be46f5_operator_call

// @f4 0x140c38b30  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_PipboyObject {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSFixedString {
public:
    const char* data;
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }

    const char* data;
};

inline void Free(void* memory)
{
    MemoryManager::GetSingleton().Deallocate(memory, false);
}

// The empty string.
extern const char str_empty[];


template <class CharT, int MAX_LENGTH, class Policy>
class BSStringT {
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT() {
        if (data) {
            Free(data);
            data = 0;
        }
    }
    const CharT* c_str() const { return data ? data : str_empty; }

    CharT* data;
    uint16_t size;
    uint16_t capacity;
};

class TESQuest {
public:
    void GetCurrentJournalText(BSStringT<char, -1, DynamicMemoryManagementPol>& text) const;
    bool GetActive() const;
    bool GetFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    char unknown00[0xf4];
    uint16_t flags;
    char unknownF6[1];
    uint8_t questType;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void SetDirty();

    uint32_t id;
    bool isDirty;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue) {
        if (!(value == newValue)) {
            value = newValue;
            SetDirty();
        }
    }

    T value;
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    Entry* Find(const Key& key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        Entry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (!entry || !entry->next) {
            return 0;
        }
        Entry* found = 0;
        do {
            if (entry->key.data == key.data) {
                found = entry;
                break;
            }
            entry = entry->next;
            if (!entry) {
                return 0;
            }
        } while (entry != sentinel);
        return found;
    }

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t allocatorUnknown;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    bool GetMember(const BSFixedString& name, PipboyValue*& value) const {
        BSTHashMap<BSFixedString, PipboyValue*>::Entry* entry = members.Find(name);
        bool found = entry != 0;
        if (found) {
            value = entry->value;
        }
        return found;
    }

    BSTHashMap<BSFixedString, PipboyValue*> members;
};

extern BSFixedString PipboyQuestData_ActiveKeySC;
extern BSFixedString PipboyQuestData_EnableKeySC;
extern BSFixedString PipboyQuestData_DescriptionKeySC;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct Event {
    uint32_t ChangeType;
    TESQuest* pQuest;
};

struct QuestChangedFunctor {
    const Event* event;
};

// The pipboy's quest objects, in pages of 32.
class PipboyQuestObjects {
public:
    struct Page {
        PipboyObject* objects[32];
        Page* next;
    };

    BSContainer::ForEachResult BSTObjectArena_ForEach_PipboyObject(const QuestChangedFunctor& functor);

    uint64_t unknown00;
    Page* firstPage;
    char unknown10[0x20];
    PipboyObject** first;
    uint32_t count;
};

BSContainer::ForEachResult PipboyQuestObjects::BSTObjectArena_ForEach_PipboyObject(const QuestChangedFunctor& aFunctor)
{
    Page* page = firstPage;
    uint32_t remaining = count;
    PipboyObject** current = first;
    PipboyObject** pageEnd = page->objects + 32;
    while (remaining) {
        PipboyObject* object = *current;
        --remaining;
        switch (aFunctor.event->ChangeType) {
        case 0: {
            PipboyValue* value = 0;
            object->GetMember(PipboyQuestData_ActiveKeySC, value);
            static_cast<PipboyPrimitiveValue<bool>*>(value)->SetValue(aFunctor.event->pQuest->GetActive());
            break;
        }
        case 1:
            if (aFunctor.event->pQuest->GetFlag(1)) {
                PipboyValue* value = 0;
                object->GetMember(PipboyQuestData_EnableKeySC, value);
                static_cast<PipboyPrimitiveValue<bool>*>(value)->SetValue(false);
            }
            break;
        case 2: {
            TESQuest* quest = aFunctor.event->pQuest;
            if (!quest || quest->questType != 6) {
                BSStringT<char, -1, DynamicMemoryManagementPol> text;
                quest->GetCurrentJournalText(text);
                const char* journalText = text.c_str();
                PipboyValue* value = 0;
                object->GetMember(PipboyQuestData_DescriptionKeySC, value);
                static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(value)->SetValue(BSFixedStringCS(journalText));
            }
            break;
        }
        }
        if (++current >= pageEnd) {
            page = page->next;
            if (page) {
                current = page->objects;
                pageEnd = page->objects + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_PipboyObject

// @f4 0x140c39080  bscore/BSTScatterTable.h:438
struct ScatterKey {
    void* first;
    uint64_t second;
    __forceinline ScatterKey(const ScatterKey& o) : first(o.first), second(o.second) {}
    __forceinline bool operator==(const ScatterKey& o) const {
        return first == o.first && second == o.second;
    }
};
typedef void* ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_BGSInstancedQuestObjective(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140c39080
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSInstancedQuestObjective(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, &slot->key, sizeof(ScatterKey), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

// @f4 0x140c392c0  shared/tesforms/character/BGSQuestObjective.h:77
namespace ns_BGSQuestObjective_VisitTargets_nsQuestMenuUtils {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  bool GetInterior() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESQuestTarget {
public:
  class REF_DATA : public TeleportPath {
  public:
    RefHandle GetReference(bool abAllowPickUpActor) const;
  };
  char pad00[0x20];
  REF_DATA **refData;
  unsigned refDataCapacity;
  unsigned refDataPad;
  unsigned refDataSize;
};
class MapMarker {
public:
  enum MARKER_SCOPE { kScopeExterior, kScopeInterior };
  static RefHandle GetTrackingRef(RefHandle ahTarget, const TeleportPath *apPathToRef, MARKER_SCOPE aeScope,
                                  bool abValidatePath);
};
extern TESObjectREFR *pPlayer_2;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  int GetItemIndex(const T &item) const {
    int index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (data[i] == item)
        index = i;
    return index;
  }
};

namespace nsQuestMenuUtils {
class GetQuestTargetInfoFunctor {
public:
  const BSTArray<TESQuestTarget *> *pTargets;
  bool bFound;
  unsigned uiFormID;
  BSContainer::ForEachResult operator()(TESQuestTarget *apTarget) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (pTargets->GetItemIndex(apTarget) != -1 && apTarget->refDataSize > 0) {
      TESQuestTarget::REF_DATA *pRefData = apTarget->refData[0];
      if (pRefData) {
        RefHandle hRef = pRefData->GetReference(true);
        NiPointer<TESObjectREFR> spRef;
        RefManager::GetSmartPointer(hRef, spRef);
        MapMarker::MARKER_SCOPE eScope =
            (spRef && pPlayer_2->GetInterior() && spRef->parentCell == pPlayer_2->parentCell)
                ? MapMarker::kScopeInterior
                : MapMarker::kScopeExterior;
        RefHandle hMarker = MapMarker::GetTrackingRef(hRef, pRefData, eScope, true);
        NiPointer<TESObjectREFR> spMarker;
        RefManager::GetSmartPointer(hMarker, spMarker);
        if (spMarker) {
          bFound = true;
          uiFormID = spMarker->formID;
          eResult = BSContainer::kStop;
        }
      }
    }
    return eResult;
  }
};
} // namespace nsQuestMenuUtils

class BGSQuestObjective {
public:
  char pad00[0x10];
  TESQuestTarget **pTargets;
  unsigned uiNumTargets;
  template <class T> void VisitTargets(T &arFunc);
};

// src: PC_PDB_2019 0x140c392c0
template <class T> void BGSQuestObjective::VisitTargets(T &arFunc) {
  for (unsigned i = 0; i < uiNumTargets; ++i) {
    if (arFunc(pTargets[i]) != BSContainer::kContinue)
      i = uiNumTargets;
  }
}
template void BGSQuestObjective::VisitTargets<nsQuestMenuUtils::GetQuestTargetInfoFunctor>(
    nsQuestMenuUtils::GetQuestTargetInfoFunctor &);
}   // namespace ns_BGSQuestObjective_VisitTargets_nsQuestMenuUtils

// @f4 0x140c39a60  game/interface/PipboyQuestData.cpp:72
namespace ns_nsQuestMenuUtils_GetQuestTargetInfoFunctor_operator_call {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  bool GetInterior() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESQuestTarget {
public:
  class REF_DATA : public TeleportPath {
  public:
    RefHandle GetReference(bool abAllowPickUpActor) const;
  };
  char pad00[0x20];
  REF_DATA **refData;
  unsigned refDataCapacity;
  unsigned refDataPad;
  unsigned refDataSize;
};
class MapMarker {
public:
  enum MARKER_SCOPE { kScopeExterior, kScopeInterior };
  static RefHandle GetTrackingRef(RefHandle ahTarget, const TeleportPath *apPathToRef, MARKER_SCOPE aeScope,
                                  bool abValidatePath);
};
extern TESObjectREFR *pPlayer_2;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T> struct BSTArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned GetItemIndex(const T &item) const {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (data[i] == item)
        index = i;
    return index;
  }
};

class QuestTargetArray : public BSTArray<TESQuestTarget *> {};

namespace nsQuestMenuUtils {
class GetQuestTargetInfoFunctor {
public:
  QuestTargetArray &rActiveTargets;
  bool bFound;
  int iFormId;
  BSContainer::ForEachResult operator()(TESQuestTarget *apTarget);
};
} // namespace nsQuestMenuUtils

// src: PC_PDB_2019 0x140c39a60
BSContainer::ForEachResult nsQuestMenuUtils::GetQuestTargetInfoFunctor::operator()(TESQuestTarget *apTarget) {
  BSContainer::ForEachResult eResult = BSContainer::kContinue;
  if (rActiveTargets.GetItemIndex(apTarget) != -1 && apTarget->refDataSize > 0) {
    TESQuestTarget::REF_DATA *pRefData = apTarget->refData[0];
    if (pRefData) {
      RefHandle htargetRef = pRefData->GetReference(true);
      NiPointer<TESObjectREFR> sptargetRef;
      RefManager::GetSmartPointer(htargetRef, sptargetRef);
      MapMarker::MARKER_SCOPE eScope =
          (sptargetRef && pPlayer_2->GetInterior() && sptargetRef->parentCell == pPlayer_2->parentCell)
              ? MapMarker::kScopeInterior
              : MapMarker::kScopeExterior;
      RefHandle htrackingRef = MapMarker::GetTrackingRef(htargetRef, pRefData, eScope, true);
      NiPointer<TESObjectREFR> sptrackingRef;
      RefManager::GetSmartPointer(htrackingRef, sptrackingRef);
      if (sptrackingRef) {
        bFound = true;
        iFormId = sptrackingRef->formID;
        eResult = BSContainer::kStop;
      }
    }
  }
  return eResult;
}
}   // namespace ns_nsQuestMenuUtils_GetQuestTargetInfoFunctor_operator_call
