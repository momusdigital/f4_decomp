// src/f4staging/f4blk_1402f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x1402f3290
namespace f4m_1402f3290 {
class NiNode;
class NiAVObject;

class ModelObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* GetAsNode();
};

class BGSModelMaterialSwap
{
public:
    void SwapMaterials(NiAVObject* apObject) const;
};

namespace BGSMod { namespace Attachment {

class LoadData
{
public:
    char pad000[8];
    ModelObject* stack[100];        // 0x008
    char pad328[0x338 - 0x328];
    NiNode* pRoot;                  // 0x338
    char pad340[4];
    uint32_t uiStackIndex;          // 0x344
};

class Mod
{
public:
    uint32_t Attach3D(LoadData& arData, const char* apSuffix) const;

private:
    uint32_t Attach3D(NiNode* apParent, NiNode* apChild, const char* apSuffix) const;

    char pad00[0x48];
    BGSModelMaterialSwap materialSwap;  // 0x48
    BSFixedString attachName;           // 0x50
};

struct Attach3DFunctor
{
    NiNode** pChild;
    uint32_t* pAttached;
    const Mod* pMod;
    const char** pSuffix;
};

void FUN_1402f4ca0(LoadData* arData, Attach3DFunctor* functor);

// src: PC_PDB_2019 0x1402f3290
uint32_t Mod::Attach3D(LoadData& arData, const char* apSuffix) const
{
    uint32_t uiattached = 0;
    if (attachName.QLength() != 0)
    {
        uint32_t index = arData.uiStackIndex;
        arData.uiStackIndex = index + 1;
        ModelObject* pchild = arData.stack[index];
        if (pchild)
        {
            NiNode* a = pchild->GetAsNode();
            if (a)
            {
                materialSwap.SwapMaterials((NiAVObject*)a);
                uiattached = Attach3D(arData.pRoot, a, apSuffix);
                if (!uiattached)
                {
                    Attach3DFunctor functor = { &a, &uiattached, this, &apSuffix };
                    FUN_1402f4ca0(&arData, &functor);
                }
            }
        }
    }
    return uiattached;
}

}}
}   // namespace f4m_1402f3290

// @f4 0x1402f3570
namespace f4m_1402f3570 {
extern "C" int FUN_141b42170(void* self);
extern "C" char FUN_1403f6880(void* self);
extern "C" char FUN_141d67dc0(void* self);
extern "C" void FUN_1403f5fa0(void* self);

struct Cls_1402f3570 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x38];
};

struct Stack_1402f3570 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" int FUN_1402f3570(Cls_1402f3570* self, void* a, void* b, void* c)
{
    int result;
    if (FUN_141b42170(&self->unk18[0x38]) != 0) {
        Stack_1402f3570 stack;
        stack.unk00 = a;
        stack.unk08 = b;
        stack.unk10 = c;
        stack.unk1c = 1;
        stack.unk18 = self->unk14;
        char r = FUN_1403f6880(b);
        if (FUN_141d67dc0(&stack) != 0) {
            if (r != 0) {
                FUN_1403f5fa0(b);
            }
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1402f3570

// @f4 0x1402f3610
namespace f4m_1402f3610 {
// addr: 0x1402f3610
// src: PC_PDB_2019 0x1402f3610
// src: Fallout 4 PC_PDB_2019 0x1402f3610

extern "C" {
void* FUN_1402f3730(const void*);
void FUN_141b0f450(char*, unsigned int*);
void* FUN_141b0efd0(char*, unsigned __int64, unsigned int, bool);
void FUN_141b10830(unsigned int&, unsigned __int64, unsigned int);
bool FUN_1402f5000(void*, void*, unsigned int, const void* const&, void* const&, void*&);
void FUN_1402f7030(void*);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_1436e2138;
extern char DAT_1436e2118[];
}

void* FUN_1402f3610(const void* apThis)
{
    void* existing = FUN_1402f3730(apThis);
    if (existing)
        return existing;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* p = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
    void* pref;
    if (p)
    {
        char* q = (char*)p;
        q[0] = q[1] = q[2] = q[3] = q[4] = q[5] = q[6] = q[7] = 0;
        q[8] = q[9] = q[10] = q[11] = 0;
        pref = p;
    }
    else
    {
        p = 0;
        pref = 0;
    }
    const void* thisCopy = apThis;
    unsigned int crc;
    FUN_141b10830(crc, (unsigned __int64)apThis, 0);
    unsigned int hash = crc;
    char functor;
    while (!FUN_1402f5000(DAT_1436e2118, DAT_1436e2138, hash, thisCopy, pref, (void*&)functor))
        FUN_1402f7030(DAT_1436e2118);
    return p;
}
}   // namespace f4m_1402f3610

// @f4 0x1402f3730
namespace f4m_1402f3730 {
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its association array hash table.  src: reasoned (key, value, next: 24 bytes)
struct ModAssociationEntry {
    const BGSMod::Attachment::Mod* key;
    void* value;
    ModAssociationEntry* next;
};

// A hash table from mod to its association array.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ModAssociationMap {
    ModAssociationEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ModAssociationEntry* entry = &entries[hash & (capacity - 1)];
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
    ModAssociationEntry* sentinel;
    uint64_t pad20;
    ModAssociationEntry* entries;
};

// The mod to its association array table.  src: reasoned (read by the getter below)
extern ModAssociationMap DAT_1436e2110;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    void* GetModAssociationArray() const;
};
}
}

// The association array of this mod (its type is not known yet), or none.  src: modding community (Buffout 4 PDB)
void* BGSMod::Attachment::Mod::GetModAssociationArray() const
{
    void* result = 0;
    ModAssociationEntry* entry = DAT_1436e2110.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402f3730

// @f4 0x1402f37b0
namespace f4m_1402f37b0 {
namespace BGSMod {
namespace Attachment {
class Mod {
public:
  void FreeModAssociationArray() const;
};
}
}
template <int N> class BGSTypedKeywordValueArray;
class TESObjectMISC;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void *FUN_1402f5cd0(BGSTypedKeywordValueArray<5> *self, unsigned int arg0);
extern void FUN_1402f6f00(const BGSMod::Attachment::Mod *const &, BGSTypedKeywordValueArray<5> *const &);

struct Entry {
  const BGSMod::Attachment::Mod *key;
  BGSTypedKeywordValueArray<5> *value;
  Entry *next;
};
struct ModTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSMod::Attachment::Mod *const &key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSMod::Attachment::Mod *const &key, BGSTypedKeywordValueArray<5> *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ModTable DAT_1436e2118;

// src: PC_PDB_2019 0x1402f37b0
void BGSMod::Attachment::Mod::FreeModAssociationArray() const {
  ModTable &table = DAT_1436e2118;
  BGSTypedKeywordValueArray<5> *pArray = 0;
  if (table.Get(this, pArray) && pArray) {
    FUN_1402f5cd0(pArray, 1);
    unsigned hash = ModTable::Hash(this);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == this) {
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (table.capacity == table.availability.freeCount) {
      if (table.entries) {
        Entry *e = table.entries;
        unsigned left = table.capacity;
        while (left--) {
          if (e->next) {
            FUN_1402f6f00(e->key, e->value);
            e->next = 0;
          }
          ++e;
        }
        Entry *buffer = table.entries;
        if (DAT_1438cce00 != 2)
          FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
        table.entries = 0;
        table.capacity = 0;
      } else {
        table.capacity = 0;
      }
      table.resetFreeSlots();
    }
  }
}
}   // namespace f4m_1402f37b0

// @f4 0x1402f3990
namespace f4m_1402f3990 {
uint64_t FUN_1402f5400(uint64_t, uint64_t);

uint64_t FUN_1402f3990(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = arg2;
    const uint64_t callResult1 = FUN_1402f5400(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1402f3990

// @f4 0x1402f3a10
namespace f4m_1402f3a10 {
typedef uint64_t (*StoredCallback1)(uint64_t);
uint64_t FUN_1402f3570(uint64_t, uint64_t, uint64_t, uint64_t);

bool FUN_1402f3a10(uint64_t *argument1,int64_t *argument2)

{
  uint32_t value1;
  int64_t value2;
  
  if (argument2 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x20)))((uint64_t)(argument2));
    if ((value2 != 0) && (value2 != *(int64_t *)*argument1)) {
      value1 = (uint32_t)(FUN_1402f3570((uint64_t)(argument1[2]),(uint64_t)(value2),(uint64_t)(*(int64_t *)*argument1),(uint64_t)(*(uint64_t *)argument1[3])));
      *(uint32_t *)argument1[1] = value1;
    }
  }
  return *(int *)argument1[1] == 0;
}
}   // namespace f4m_1402f3a10

// @f4 0x1402f3a90
namespace f4m_1402f3a90 {
struct TestedItem;
struct TestContext;
struct TestArgument;

TestArgument* FUN_14008a430(TestContext* context);

// Interface whose second virtual decides whether an item passes.
struct ItemFilter
{
    virtual void Release();
    virtual bool Accepts(TestedItem* item, TestArgument* argument);
};

// Object that carries the filter interface after its own vtable.
struct FilterOwner
{
    void* vtable;
    ItemFilter filter;
};

// Visitor that records whether every visited item passes the owner's filter.
struct FilterVisitor
{
    bool* result;
    FilterOwner** owner;
    TestContext* context;

    uint32_t FUN_1402f3a90(TestedItem* item);
};

// A missing item counts as passing; returns 1 to keep visiting while it holds.
uint32_t FilterVisitor::FUN_1402f3a90(TestedItem* item)
{
    *result = !item || (*owner)->filter.Accepts(item, FUN_14008a430(context));
    return *result != false;
}
}   // namespace f4m_1402f3a90

// @f4 0x1402f3b30
namespace f4m_1402f3b30 {
// src: reasoned name. Per-form callback: looks up the form's 'APPA' data and records whether its keyword list holds
// the keyword picked by the owner's index (+0xc0, form-list type 2); keeps iterating until one is found.

struct TESForm;
struct KeywordList;
struct BGSKeyword;

struct AppaData
{
    void* unk00;
    KeywordList* keywords;        // 08: start of the keyword list
};

AppaData* FUN_140154b60(TESForm* form, uint32_t signature);
BGSKeyword* FUN_140569070(uint32_t type, uint32_t index);
bool FUN_1402f6790(KeywordList** list, BGSKeyword* keyword);

struct KeywordIndexOwner
{
    char unk00[0xc0];
    uint16_t keywordIndex;   // c0
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FindAppaKeywordFunctor
{
    bool* found;
    KeywordIndexOwner* owner;

    ForEachResult operator()(TESForm* form);
};

ForEachResult FindAppaKeywordFunctor::operator()(TESForm* form)
{
    AppaData* data = FUN_140154b60(form, 0x41505041);
    *found = data && FUN_1402f6790(&data->keywords, FUN_140569070(2, owner->keywordIndex));
    return *found ? kStop : kContinue;
}
}   // namespace f4m_1402f3b30

// @f4 0x1402f3bd0
namespace f4m_1402f3bd0 {
struct TESForm {
    bool IsDeleted() const { return (flags >> 15) & 1; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

struct Owner;
int32_t FUN_14015b3d0(Owner* owner, TESForm* form);

struct CountVisitor {
    uint32_t FUN_1402f3bd0(TESForm* form);

    Owner* owner;
    uint32_t* count;
};

// Clears the count for a flagged form the owner rejects.
uint32_t CountVisitor::FUN_1402f3bd0(TESForm* form) {
    uint32_t result = 0;
    if (form && form->IsDeleted() && FUN_14015b3d0(owner, form) == 0) {
        *count = result;
    }
    result = *count > result;
    return result;
}
}   // namespace f4m_1402f3bd0

// @f4 0x1402f3c40
namespace f4m_1402f3c40 {
class BGSKeyword;

template <int Type>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKey) const;
};

struct ModObjectEntry
{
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
    BGSTypedKeywordValueArray<4> keywords;
};

struct ModChanceEvaluator
{
    ModObjectEntry* primaryObject;
    uint32_t* bestChance;
    bool* stopSearch;
    ModObjectEntry** fallbackObject;

    uint32_t FUN_1402f3c40(BGSKeyword* apKey, uint32_t auiChance);
};

uint32_t ModChanceEvaluator::FUN_1402f3c40(BGSKeyword* apKey, uint32_t auiChance)
{
    if (apKey != nullptr)
    {
        if (auiChance == 0)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else if (auiChance >= 100)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 100;
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = auiChance;
                }
                else
                {
                    *bestChance = (*bestChance > auiChance) ? *bestChance : auiChance;
                }
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                uint32_t remaining = 100u - auiChance;
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = remaining;
                }
                else
                {
                    *bestChance = (*bestChance > remaining) ? *bestChance : remaining;
                }
            }
        }
    }

    return *stopSearch ? 0u : 1u;
}
}   // namespace f4m_1402f3c40

// @f4 0x1402f3d70
namespace f4m_1402f3d70 {
// src: reasoned name. SumKeywordValuesFunctor::operator(): per-form callback that, for each keyword form (type 4), looks up the form at the running index in
// the source file; when that form is type 0xb and the keyword passes the filter (or is in the owner's keyword list),
// its float value at +0x30 is added to the total. The index advances on every call.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;
};

struct ValueForm
{
    char unk00[0x1a];
    uint8_t formType;
    char unk1b[0x30 - 0x1b];
    float value;
};

struct FormSource;
ValueForm* FUN_1404b0880(FormSource* source, uint32_t index);

struct KeywordFilter
{
    virtual void Unk00();
    virtual bool Matches(TESForm* form, void* extra);
};

struct FilterOwner
{
    virtual ~FilterOwner();
    KeywordFilter filter;
};

struct KeywordList;
bool FUN_1402f6810(KeywordList* list, TESForm* form);

struct KeywordHolder
{
    char unk00[0xb0];
    KeywordList* keywords;
};

struct SumKeywordValuesFunctor
{
    FormSource** source;
    uint32_t* index;
    FilterOwner** filter;
    int* total;
    KeywordHolder* holder;

    int operator()(TESForm* form);
};

int SumKeywordValuesFunctor::operator()(TESForm* form)
{
    if (form && form->formType == 4) {
        ValueForm* value = FUN_1404b0880(*source, *index);
        if (value && value->formType == 0xb) {
            if (*filter && (*filter)->filter.Matches(form, 0))
                *total += (int)value->value;
            else if (FUN_1402f6810((KeywordList*)&holder->keywords, form))
                *total += (int)value->value;
        }
    }
    ++*index;
    return 1;
}
}   // namespace f4m_1402f3d70

// @f4 0x1402f3e40
namespace f4m_1402f3e40 {
// addr: 0x1402f3e40
// src: reasoned from disassembly and shared BSTArray RTTI

class BSScrapArrayAllocator;

struct Mod_1402f3e40;
extern "C" void* FUN_1402f1dd0(Mod_1402f3e40* mod);

struct Array_1402f3e40 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Holder_1402f3e40 {
    void* current;
    Array_1402f3e40* arr;
};

int FUN_1402f3e40(Holder_1402f3e40* self, Mod_1402f3e40* mod)
{
    if (FUN_1402f1dd0(mod) == self->current) {
        Array_1402f3e40* arr = self->arr;
        uint32_t cap = arr->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(arr));
        uint32_t index = arr->base.AddUninitialized(functor, cap, 8);
        if (index != 0xffffffff) {
            Mod_1402f3e40** slot = &static_cast<Mod_1402f3e40**>(arr->data)[index];
            if (slot != NULL) {
                *slot = mod;
            }
        }
    }
    return true;
}
}   // namespace f4m_1402f3e40

// @f4 0x1402f3f20
namespace f4m_1402f3f20 {
extern BSFixedString DAT_146542bc0;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};
class NiAVObject : public NiObjectNET {};

namespace BSConnectPoint { struct Parent; }
typedef BSConnectPoint::Parent* Entry;

template <class T> struct Arr
{
    struct iterator { iterator(T* ap) : p(ap) {} bool operator!=(const iterator& r) const { return p != r.p; }
        iterator& operator++() { ++p; return *this; } T& operator*() const { return *p; } T* p; };
    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};
class ParentsExtra : public NiExtraData
{
public:
    Arr<Entry> kParents;
};

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

struct InnerLambda
{

    Entry& rEntry;
    bool& rbFound;
};
BSVisit::BSVisitControl FUN_1402f54d0(NiAVObject* apRoot, InnerLambda& arVisitor);

struct OuterLambda
{
    NiAVObject* pRoot;
    BSVisit::BSVisitControl FUN_1402f3f20(NiAVObject* apPartObj) const;
};

// src: PC_PDB_2019 0x1402f3f20
// For each connect-point parent on this part, walk the root's nodes looking for it.
BSVisit::BSVisitControl OuterLambda::FUN_1402f3f20(NiAVObject* apPartObj) const
{
    NiAVObject* pVisitRoot = pRoot;
    if (apPartObj)
    {
        ParentsExtra* pExtra = (ParentsExtra*)apPartObj->GetExtraData(DAT_146542bc0);
        if (pExtra)
        {
            for (Entry& rEntry : pExtra->kParents)
            {
                bool bFound = false;
                InnerLambda kVisitor = { rEntry, bFound };
                if (rEntry)
                    FUN_1402f54d0(pVisitRoot, kVisitor);
                else
                    FUN_1402f54d0(pVisitRoot, kVisitor);
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1402f3f20

// @f4 0x1402f3fd0
namespace f4m_1402f3fd0 {
struct Holder
{
    uint8_t* value;
};

void FUN_1402f54d0(uint8_t* object, void** context);

int FUN_1402f3fd0(Holder* holder, void* argument)
{
    uint8_t result;
    void* context[2];
    context[0] = argument;
    context[1] = &result;
    result = 0;
    FUN_1402f54d0(holder->value, context);
    return 1;
}
}   // namespace f4m_1402f3fd0
