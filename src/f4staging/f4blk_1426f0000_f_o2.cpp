// src/f4staging/f4blk_1426f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include <new>

// @f4 0x1426ff040
namespace f4m_1426ff040 {
namespace BSScript {
class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType { TypeOnly = 3 };
    class SimpleValue {
    public:
        unsigned eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
        bool operator==(const SimpleValue& arOther) const;
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };

    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned uiPropertyCount : 29;

    const PropertySetting* properties() const {
        return reinterpret_cast<const PropertySetting*>(this + 1);
    }
    bool operator==(const BoundScript& arOther) const;
};

// src: PC_PDB_2019 0x1426ff040
bool BoundScript::operator==(const BoundScript& arOther) const
{
    bool skipValues = false;
    bool equal = sType.pData == arOther.sType.pData && uiPropertyCount == arOther.uiPropertyCount;
    if (equal && eDiffType != arOther.eDiffType) {
        equal = eDiffType != TypeOnly && arOther.eDiffType != TypeOnly;
    } else if (equal && eDiffType == TypeOnly) {
        skipValues = true;
    }

    if (!skipValues) {
        const unsigned count = uiPropertyCount;
        for (unsigned i = 0; equal && i < count; ++i) {
            bool found = false;
            const PropertySetting& property = properties()[i];
            for (unsigned j = 0; !found && j < count; ++j) {
                const PropertySetting& other = arOther.properties()[j];
                if (property.name.pData == other.name.pData) {
                    found = true;
                    equal = property.value == other.value;
                }
            }
            if (!found)
                equal = false;
        }
    }
    return equal;
}
}
}   // namespace f4m_1426ff040

// @f4 0x1426ff170
namespace f4m_1426ff170 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

void* FUN_141b41e60(void*);
void* FUN_141b41ed0(void*, void*, int);
void* FUN_1426fd360(void*, void*);
void* FUN_1426fe570(void*);

void FUN_1426ff170(Object* apArg1, int apArg2)
{
    if ((unsigned int)apArg2 < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
    {
        if (((unsigned int)(apArg2 + 1)) < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
        {
            Object2* sub = (Object2*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            Object3* sub2 = (Object3*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg2) << 5));
            FUN_141b41ed0(&sub2->m18, &sub->m18, apArg2);
            void* p1 = &sub->m20;
            void* p2 = &sub2->m20;
            if (p1 != p2)
            {
                FUN_1426fe570(p2);
                if (p2 != 0)
                {
                    FUN_1426fd360(p2, p1);
                }
            }
            unsigned __int64 value6 = ((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5;
            FUN_1426fe570((uint8_t*)&apArg1->m20 + (((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            FUN_141b41e60((uint8_t*)&apArg1->m18 + value6);
        }
        apArg1->m10 = (((unsigned int)apArg1->m10 >> 3) * 8 - 8) | (apArg1->m10 & 7);
    }
}
}   // namespace f4m_1426ff170

// @f4 0x1426ff240
namespace f4m_1426ff240 {
struct BoundScript;
struct Object2;
struct Object3;

struct BoundScript
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned short m20;
    short m22;
    uint8_t pad24[0x4];
    void* m28;
    void* m30;
};

struct Object3
{
    unsigned short m0;
    unsigned short m2;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

void FUN_141b41ed0(void*, void*, void*, void*);
void FUN_1426fe570(void*);

unsigned char FUN_1426ff240(BoundScript* apThis, int auiPropToReplaceIndex, void* asNewPropName, Object3* aNewPropValue)
{
    bool value10 = ((unsigned int)auiPropToReplaceIndex < ((unsigned int)((unsigned int)apThis->m10 >> 3)));
    if (value10 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + (((unsigned __int64)(unsigned int)auiPropToReplaceIndex) << 5));
        FUN_141b41ed0(&sub->m18, asNewPropName, asNewPropName, aNewPropValue);
        int value3 = sub->m20;
        sub->m20 = aNewPropValue->m0;
        int value4 = aNewPropValue->m2;
        aNewPropValue->m0 = value3;
        int value5 = sub->m22;
        sub->m22 = value4;
        aNewPropValue->m2 = value5;
        void* value6 = (&aNewPropValue->m8)[0];
        aNewPropValue->m8 = sub->m28;
        sub->m28 = value6;
        void* value8 = aNewPropValue->m10;
        aNewPropValue->m10 = (&sub->m30)[0];
        sub->m30 = value8;
    }
    FUN_1426fe570(aNewPropValue);
    return value10;
}
}   // namespace f4m_1426ff240

// @f4 0x1426ff320
namespace f4m_1426ff320 {
// src: reasoned name. Destroys the named entries stored inline after the header (count in the upper 29 bits of the
// word at +0x10) and sets the count to zero, keeping the low flag bits.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct EntryValue1426ff320;
void FUN_1426fe570(EntryValue1426ff320* value) throw();   // value destructor

struct EntryValue1426ff320
{
    ~EntryValue1426ff320() { FUN_1426fe570(this); }

    void* data;
};

struct NamedEntry1426ff320
{
    BSFixedString name;          // 00
    EntryValue1426ff320 value;   // 08
    char unk10[0x20 - 0x10];
};

struct NamedEntryList1426ff320
{
    void Clear();

    char unk00[0x10];
    uint32_t flags : 3;          // 10
    uint32_t count : 29;
    uint32_t pad14;
    NamedEntry1426ff320 entries[1];   // 18
};

void NamedEntryList1426ff320::Clear()
{
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
        entries[i].~NamedEntry1426ff320();
    count = 0;
}
}   // namespace f4m_1426ff320

// @f4 0x1426ff390
namespace f4m_1426ff390 {
struct TargetDetail_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t ref;   
};

struct TargetEntry_1426ff390
{
    uint64_t unk00; 
    TargetDetail_1426ff390 detail; 
};

struct TargetArray_1426ff390
{
    uint32_t unk00; 
    uint32_t count; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint64_t unk10; 
    uint64_t unk18; 
    TargetEntry_1426ff390* data; 
};

struct Target_1426ff390
{
    uint64_t unk00; 
    TargetArray_1426ff390 array; 
};

struct SourceDetail_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
};

struct SourceElement_1426ff390
{
    void* text; 
    SourceDetail_1426ff390 detail; 
};

struct Source_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
    SourceElement_1426ff390 elements[1]; 
};

struct KeyLocal_1426ff390
{
    uint32_t hash; 
};

struct LookupResult_1426ff390
{
    uint64_t value; 
};

struct NoOpFunctor_1426ff390
{
};

void FUN_141325b50(TargetEntry_1426ff390* entry, TargetDetail_1426ff390* detail);
void FUN_1426fe570(TargetDetail_1426ff390* detail);
void FUN_141b41e60(void* object);
void FUN_141b10830(uint32_t* hash, void* text, uint32_t flags);
bool FUN_1426e7f30(TargetArray_1426ff390* array, TargetEntry_1426ff390* data, uint32_t hash, SourceElement_1426ff390* element, SourceDetail_1426ff390* detail, NoOpFunctor_1426ff390* functor);
void FUN_1426eadd0(TargetArray_1426ff390* array);

void FUN_1426ff390(Source_1426ff390* source, Target_1426ff390* target, bool clear)
{
    if (clear)
    {
        TargetEntry_1426ff390* entry = target->array.data;
        if (entry != 0)
        {
            uint32_t remaining = target->array.count;
            if (remaining != 0)
            {
                while (remaining--)
                {
                    TargetDetail_1426ff390* detail = &entry->detail;
                    uint64_t zero = 0;
                    if (detail->ref != zero)
                    {
                        FUN_141325b50(entry, detail);
                        detail->ref = zero;
                        FUN_1426fe570(detail);
                        FUN_141b41e60(entry);
                    }
                    ++entry;
                }
            }
        }
        else
        {
            target->array.count = 0;
        }
        target->array.unk08 = target->array.count;
        target->array.unk0c = target->array.count;
    }

    uint32_t count = source->count >> 3;
    if (count != 0)
    {
        TargetArray_1426ff390* array = &target->array;
        NoOpFunctor_1426ff390 functor;
        KeyLocal_1426ff390 key;
        for (uint32_t i = 0; i < count; ++i)
        {
            SourceElement_1426ff390* element = &source->elements[i];
            FUN_141b10830(&key.hash, element->text, 0);
            uint32_t hash = key.hash;
            while (!FUN_1426e7f30(array, array->data, hash, element, &element->detail, &functor))
            {
                FUN_1426eadd0(array);
            }
        }
    }
}
}   // namespace f4m_1426ff390

// @f4 0x1426ff4c0
namespace f4m_1426ff4c0 {
extern "C" {
void FUN_141b41ca0(void* dst);
void FUN_141b41d70(void* dst, const void* src);
void FUN_1426fd360(void* dst, const void* src);
}

// A 32-byte record: a shared handle followed by a value and two spare slots.
struct Record {
    void* handle;
    uint32_t kind;
    uint32_t padding0C;
    uint64_t slot10;
    uint64_t slot18;
};

struct EntryList {
    uint32_t first;
    uint32_t padding04;
    void* handle08;
    uint32_t flags : 3;
    uint32_t count : 29;
    Record records[1];
};

EntryList* FUN_1426ff4c0(EntryList* self, const void* source, uint32_t flags, uint32_t count, Record* copyFrom)
{
    self->first = 0;
    FUN_141b41d70(&self->handle08, source);
    self->flags = flags;
    self->count = count;

    if (copyFrom) {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                FUN_141b41d70(record, &copyFrom[i]);
                FUN_1426fd360(&record->kind, &copyFrom[i].kind);
            }
        }
    } else {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                FUN_141b41ca0(record);
                record->kind = 0x10000;
                record->slot18 = 0;
                record->slot10 = 0;
            }
        }
    }
    return self;
}
}   // namespace f4m_1426ff4c0

// @f4 0x1426ff5d0
namespace f4m_1426ff5d0 {
struct TargetObject
{
    void* vtable;
    void* unk08;
};

extern "C" void* FUN_140158810(void* self);

extern "C" void* FUN_1426ff5d0(TargetObject* self)
{
    void* vtable = self->vtable;

    if (vtable != nullptr)
    {
        return (void*)((uintptr_t)vtable + 8);
    }

    if (self->unk08 != nullptr)
    {
        return (void*)((uintptr_t)self->unk08 + 8);
    }

    return FUN_140158810(self);
}
}   // namespace f4m_1426ff5d0

// @f4 0x1426ff600
namespace f4m_1426ff600 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint32_t flags;
};

struct Container
{
    Entry* first;
    Entry* second;
};

int32_t FUN_1426ff600(Container* object)
{
    Entry* first = object->first;
    int32_t result = 3;
    if (first != NULL && object->second != NULL)
    {
        return (int32_t)(first->flags << 29) >> 29;
    }
    Entry* second = object->second;
    if (second != NULL)
    {
        if ((second->flags & 7) != result)
            return 2;
    }
    else if (first != NULL)
    {
        if (((uint8_t)first->flags & 7) != result)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1426ff600

// @f4 0x1426ff660
namespace f4m_1426ff660 {
struct Object_1426ff660 {
    void* first;   // 00
    void* second;  // 08
};
void FUN_1426ff8d0(void* first, void* second, void* argument);

// Calls FUN_1426ff8d0 with the object's two pointers and the argument.
void FUN_1426ff660(Object_1426ff660* object, void* argument)
{
    FUN_1426ff8d0(object->first, object->second, argument);
}
}   // namespace f4m_1426ff660

// @f4 0x1426ff680
namespace f4m_1426ff680 {
// src: reasoned names based on the two inline tables and the temporary search tree
struct ScriptTableEntry {
    const char* name;
    const void* type;
    uint64_t value;
    uint64_t flags;
};

struct ScriptEntryTable {
    const void* owner;
    const void* metadata;
    uint32_t unitCount;
    // First entry in the trailing storage.
    ScriptTableEntry entries[1];
};

struct ScriptEntryTables {
    const ScriptEntryTable* base;
    const ScriptEntryTable* overrides;
};

struct ScriptSearchNode {
    BSFixedString keys[6];
    ScriptSearchNode* next;
    const void* values[6];
    uint32_t count;
};

struct ScriptSearchTree {
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    ScriptSearchNode* head;
    ScriptSearchNode* freeNodes;
};

struct ScriptStringMatch {
    BSFixedString name;
    const void* value;
};

struct ScriptMatchList {
    uint16_t* indices;
    uint32_t count;
};

void FUN_141b13830(ScriptSearchTree* tree);
void FUN_141b41ca0(BSFixedString* string);
void FUN_141b41d70(BSFixedString* string, const BSFixedString& source);
void FUN_141b41e60(BSFixedString* string);
ScriptSearchNode* FUN_141b138a0(ScriptSearchTree* tree, size_t size);
void FUN_142701850(ScriptSearchTree* tree, const ScriptTableEntry* first, const ScriptTableEntry* last);
void FUN_1427001f0(ScriptSearchTree* tree, ScriptSearchNode* node, uint32_t* addNode,
                  ScriptStringMatch* match, const ScriptTableEntry* first, const ScriptTableEntry* last,
                  ScriptMatchList* matches, bool includeExisting);
void FUN_142700b40(ScriptSearchTree* tree);

// src: reasoned name from the table traversal and accumulated match count
uint32_t CountScriptEntryMatches(const ScriptEntryTables* tables)
{
    ScriptSearchTree tree;
    FUN_141b13830(&tree);
    tree.count = 0;
    tree.capacity = 6;
    tree.head = nullptr;
    tree.freeNodes = nullptr;

    ScriptSearchNode* root = FUN_141b138a0(&tree, 0x80);
    root->count = 0;
    root->next = nullptr;
    tree.head = root;

    if (tables->base) {
        for (uint32_t index = 0; index < (tables->base->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->base->entries[index];
            FUN_142701850(&tree, entry, entry);
        }
    }

    if (tables->overrides) {
        for (uint32_t index = 0; index < (tables->overrides->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->overrides->entries[index];
            if (!tree.head) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = FUN_141b138a0(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 0;
                tree.head = node;
                node->next = nullptr;
            }

            ScriptStringMatch match;
            FUN_141b41ca0(&match.name);
            match.value = nullptr;
            uint32_t addNode = 0;
            uint16_t matchIndex;
            ScriptMatchList matches;
            matches.indices = &matchIndex;
            matches.count = 1;
            ScriptSearchNode* head = tree.head;
            FUN_1427001f0(&tree, head, &addNode, &match, entry, entry, &matches, false);

            if (addNode) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = FUN_141b138a0(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 1;
                node->next = head;
                FUN_141b41d70(&node->keys[0], match.name);
                node->values[0] = match.value;
                tree.head = node;
            }
            tree.count += matches.count;
            FUN_141b41e60(&match.name);
        }
    }

    const uint32_t count = tree.count;
    FUN_142700b40(&tree);
    return count;
}
}   // namespace f4m_1426ff680

// @f4 0x1426ff890
namespace f4m_1426ff890 {
struct Part_1426ff890 {
    char pad00[0x10];
    uint32_t bits;  // 10
};
struct Pair_1426ff890 {
    Part_1426ff890* first;
    Part_1426ff890* second;
};

// The combined size in bytes (bits / 8) of both parts.
uint32_t FUN_1426ff890(const Pair_1426ff890* pair)
{
    uint32_t first = pair->first ? pair->first->bits >> 3 : 0;
    uint32_t second = pair->second ? pair->second->bits >> 3 : 0;
    return second + first;
}
}   // namespace f4m_1426ff890

// @f4 0x1426ffca0
namespace f4m_1426ffca0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSFixedString26ff
{
    void* data;
};

struct Entry26ff
{
    BSFixedString26ff name;   // +0x00
    unsigned char value[16];  // +0x08
};

void FUN_141b41d70(void*, void*, void*);
void FUN_141b41e40(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b41fc0(void*, void*);
void FUN_1426fd360(void*, void*);
void FUN_1426fe570(void*);
void FUN_1426ffdb0(void*, void*);

int FUN_1426ffca0(Object* apArg1, void* apArg2, void* apArg3)
{
    Entry26ff entry;
    FUN_141b41d70(&entry.name, apArg2, apArg3);
    FUN_1426fd360(entry.value, apArg3);
    Object4* value = (Object4*)((uint8_t*)apArg1->m0->m0 + (((unsigned __int64)(unsigned int)apArg1->m8->m0) << 5));
    BSFixedString26ff tmp3;
    FUN_141b41e40(&tmp3, &entry.name);
    FUN_141b41fc0(&entry.name, value);
    FUN_141b41fc0(value, &tmp3);
    FUN_141b41e60(&tmp3);
    FUN_1426ffdb0(&value->m8, entry.value);
    FUN_1426fe570(entry.value);
    FUN_141b41e60(&entry.name);
    ++apArg1->m8->m0;
    return 1;
}
}   // namespace f4m_1426ffca0

// @f4 0x1426ffd60
namespace f4m_1426ffd60 {
uint64_t FUN_141b41e40(uint64_t);
uint64_t FUN_141b41fc0(uint64_t, uint64_t);
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_1426ffd60(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    FUN_141b41e40(reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_141b41fc0(arg2, arg1);
    FUN_141b41fc0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult4 = FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult4;
}
}   // namespace f4m_1426ffd60

// @f4 0x1426ffdb0
namespace f4m_1426ffdb0 {
// src: PC_PDB_2019 0x1426ffdb0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSSwap with its parameters); the body of the primary template is ours
template <class T>
void BSSwap(T& at1, T& at2)
{
    T temp = at1;
    at1 = at2;
    at2 = temp;
}

namespace BSScript
{
namespace BoundScript
{
// src: PDB 1.10.155 (the enumeration; the value used is the one the move constructor leaves behind)
enum DiffType
{
    DIFF_TYPE_ZERO = 0,
    DIFF_TYPE_ONE = 1
};

// src: PDB 1.10.155 (members, the move constructor, the destructor and the move assignment with their parameters); the
// bodies are ours, written from the game's own copies (0x1426fd5b0, 0x1426fd350, 0x1426fd630): the move constructor
// takes the type, the diff type and the data (element by element) and leaves the source empty, the move assignment
// exchanges them, and the destructor destructs the value through the private DestructValue
class SimpleValue
{
public:
    SimpleValue(SimpleValue&& aValue) : eType(aValue.eType), eDiffType(aValue.eDiffType)
    {
        aValue.eType = 0;
        aValue.eDiffType = DIFF_TYPE_ONE;
        data[0] = aValue.data[0];
        aValue.data[0] = 0;
        data[1] = aValue.data[1];
        aValue.data[1] = 0;
    }

    ~SimpleValue() { DestructValue(); }

    SimpleValue& operator=(SimpleValue&& aValue)
    {
        unsigned int uiType = eType;
        eType = aValue.eType;
        aValue.eType = uiType;
        DiffType eDiff = eDiffType;
        eDiffType = aValue.eDiffType;
        aValue.eDiffType = eDiff;
        BSSwap(aValue.data[0], data[0]);
        BSSwap(aValue.data[1], data[1]);
        return *this;
    }

private:
    void DestructValue();

    unsigned int eType : 16;
    DiffType eDiffType : 16;
    __int64 data[2];
};
}
}

// src: PDB 1.10.155
template <>
void BSSwap<BSScript::BoundScript::SimpleValue>(BSScript::BoundScript::SimpleValue& at1, BSScript::BoundScript::SimpleValue& at2)
{
    BSScript::BoundScript::SimpleValue temp(static_cast<BSScript::BoundScript::SimpleValue&&>(at2));
    at2 = static_cast<BSScript::BoundScript::SimpleValue&&>(at1);
    at1 = static_cast<BSScript::BoundScript::SimpleValue&&>(temp);
}
}   // namespace f4m_1426ffdb0

// @f4 0x1426ffe90
namespace f4m_1426ffe90 {
extern void FUN_1426ffef0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1426ffe90(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1426ffef0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1426ffe90

// @f4 0x1426ffef0
namespace f4m_1426ffef0 {
void FUN_141b41e60(BSFixedString* name);

struct TreeNode
{
    BSFixedString keys[6];       // +0x00
    TreeNode* children[7];       // +0x30
    uint32_t count;              // +0x68
};

struct NodeTree
{
    void* allocator;             // +0x00
    uint32_t unk08;              // +0x08
    uint32_t freeCount;          // +0x0C
    void* unk10;                 // +0x10
    TreeNode* freeList;          // +0x18

    void FUN_141b138c0(TreeNode* node);
    void FUN_1426ffef0(TreeNode** slot, void* context, bool release);
};

// Releases a node and its whole subtree: each child before its key, then the last child; the node
// itself is either freed or pushed onto the tree's free list. The slot is cleared afterwards.
void NodeTree::FUN_1426ffef0(TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            BSFixedString* key = node->keys;
            TreeNode** child = node->children;
            do
            {
                FUN_1426ffef0(child, context, release);
                FUN_141b41e60(key);
                ++child;
                ++key;
            } while (--count);
            FUN_1426ffef0(child, context, release);
        }
        if (release)
        {
            FUN_141b138c0(node);
            freeCount -= 6;
        }
        else
        {
            node->children[0] = freeList;
            node->count = 0;
            freeList = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1426ffef0

// @f4 0x1426fffe0
namespace f4m_1426fffe0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

void FUN_1426fd360(void* dst, const void* src) throw();

struct Value_1426fffe0
{
    char data[0x18];
};

struct Entry_1426fffe0
{
    Entry_1426fffe0(const Entry_1426fffe0& other) throw() : name(other.name)
    {
        FUN_1426fd360(&value, &other.value);
    }

    BSFixedString name;     // 0x00
    Value_1426fffe0 value;  // 0x08
};

struct EntryArray_1426fffe0
{
    void* unknown00;
    Entry_1426fffe0* data;  // 0x08
};

void FUN_1426fffe0(EntryArray_1426fffe0* array, uint32_t index, uint32_t count, const Entry_1426fffe0* source)
{
    Entry_1426fffe0* dest = array->data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (dest) Entry_1426fffe0(*source);
        ++dest;
    }
}
}   // namespace f4m_1426fffe0
