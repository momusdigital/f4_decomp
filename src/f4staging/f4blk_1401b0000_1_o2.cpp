// src/f4staging/f4blk_1401b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1401b1000
namespace f4m_1401b1000 {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void FUN_1401a5f50(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void FUN_1401b1000(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        FUN_1401a5f50(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}
}   // namespace f4m_1401b1000

// @f4 0x1401b10e0
namespace f4m_1401b10e0 {
extern "C" float FUN_14008b380(void* self);
extern "C" void FUN_140087090(void* self);

extern "C" void FUN_1401b10e0(void* self, void* unused, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* o = reinterpret_cast<uint8_t*>(obj);
    float value = FUN_14008b380(*reinterpret_cast<void**>(o + 0x18));
    float sum = value + *reinterpret_cast<float*>(p + 0x18);
    float result = 0.0f;
    if (sum >= 0.0f) {
        result = sum;
    }
    *reinterpret_cast<float*>(p + 0x10) = result;
    FUN_140087090(*reinterpret_cast<void**>(o + 0x18));
}
}   // namespace f4m_1401b10e0

// @f4 0x1401b1130
namespace f4m_1401b1130 {
struct Record_1401b1130
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    void* data;
};

extern void FUN_1400948e0(void* data);

void FUN_1401b1130(const void*, const void*, const Record_1401b1130* record)
{
    FUN_1400948e0(record->data);
}
}   // namespace f4m_1401b1130

// @f4 0x1401b1140
namespace f4m_1401b1140 {
struct Object;
struct Arg2;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x4];
	unsigned int u1c;
};

void FUN_1400986c0(unsigned __int64, Type2_10*);
unsigned __int64 FUN_1401b0ec0(Type2_10*);
void FUN_1400894f0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1401b1140(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Type2_10* v0 = apThis->p10;
	FUN_1400986c0(apArg2->u18, v0);
	Type2_10* v1 = apThis->p10;
	if (((unsigned char)(v1->u1c >> 0x11) & 1))
	{
	unsigned int v2 = v1->u1c >> 0x11;
	unsigned __int64 r1 = FUN_1401b0ec0(v1);
	if (r1)
	{
	unsigned __int64 v3 = r1;
	unsigned __int64 r2 = FUN_1401b0ec0(v1);
	unsigned __int64 v4 = r2;
	FUN_1400894f0(apArg2->u18, r2, v1->u10, auiArg1);
	}
	}
}
}   // namespace f4m_1401b1140

// @f4 0x1401b11b0
namespace f4m_1401b11b0 {
struct Unused;
struct Target;

// A source with a 32-bit value at +0x10.  src: reasoned name
struct Source {
    char unknown000[0x10];
    uint32_t value;
};

// An object whose target sits at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    Target* target;
};

void FUN_14008abd0(Target* target, uint32_t* value);

// Hands the source's value to the holder's target.
void FUN_1401b11b0(const Source* source, Unused* unused, Holder* holder)
{
    uint32_t value = source->value;
    FUN_14008abd0(holder->target, &value);
}
}   // namespace f4m_1401b11b0

// @f4 0x1401b11d0
namespace f4m_1401b11d0 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_140086740(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1401b11d0(Object* apThis, void*, Arg2* apArg2)
{
	FUN_140086740(apArg2->u18, apThis->u10, 0);
}
}   // namespace f4m_1401b11d0

// @f4 0x1401b11f0
namespace f4m_1401b11f0 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void FUN_140087090(ExtraDataList* extra, float timeLeft);

class SetTimeLeftFunctor : public StackDataWriteFunctor
{
public:
    void FUN_1401b11f0(TESBoundObject&, InventoryStack& stack);
private:
    float timeLeft;
};

void SetTimeLeftFunctor::FUN_1401b11f0(TESBoundObject&, InventoryStack& stack)
{
    FUN_140087090(stack.extra, timeLeft);
}
}   // namespace f4m_1401b11f0

// @f4 0x1401b1200
namespace f4m_1401b1200 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1200 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401b1200(Owner_1401b1200* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1200

// @f4 0x1401b1220
namespace f4m_1401b1220 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1220 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401b1220(Owner_1401b1220* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1220

// @f4 0x1401b1240
namespace f4m_1401b1240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1401b1240(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401b1240

// @f4 0x1401b1270
namespace f4m_1401b1270 {
uint64_t FUN_1401b1270(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 4) + value2);
    return arg2;
}
}   // namespace f4m_1401b1270

// @f4 0x1401b14f0
namespace f4m_1401b14f0 {
struct FixedNodeName
{
    const char* text;
};

struct SceneNode;
typedef SceneNode* (*FindNodeByName)(SceneNode*, const FixedNodeName*);

struct SceneNode
{
    const char* dispatch;

    SceneNode* Find(const FixedNodeName* name)
    {
        return (*reinterpret_cast<const FindNodeByName*>(dispatch + 0x170))(this, name);
    }
};

struct ProjectileNodeSet
{
    void* dispatch;
    FixedNodeName* nodeNames;
    uint32_t nameCapacity;
    uint32_t nameStorage;
    uint32_t nameCount;
    uint32_t nodeFlags;
    void* nodeOwner;
    SceneNode* root;
};

struct NodeVisitor
{
    ProjectileNodeSet* owner;
    SceneNode** target;
};

extern uint32_t DAT_1458d4ac0;
extern FixedNodeName DAT_1458d4ab8;
extern FixedNodeName DAT_1458d4ac8;

void FUN_141b41d40(FixedNodeName* name, const char* text);
void FUN_142b59810();
void FUN_142b59820();
int FUN_142936bcc(void (*cleanup)());
void FUN_1401b1c00(SceneNode* root, NodeVisitor* visitor);

void FUN_1401b14f0(ProjectileNodeSet* nodes)
{
    const FixedNodeName* name = &DAT_1458d4ab8;
    if (!(DAT_1458d4ac0 & 1))
    {
        DAT_1458d4ac0 |= 1;
        FUN_141b41d40(&DAT_1458d4ab8, "ProjectileNode");
        FUN_142936bcc(FUN_142b59810);
    }
    if (!(DAT_1458d4ac0 & 2))
    {
        DAT_1458d4ac0 |= 2;
        FUN_141b41d40(&DAT_1458d4ac8, "P-ProjectileNode");
        FUN_142936bcc(FUN_142b59820);
    }

    if (nodes->root)
    {
        if (nodes->nameCount > 1)
            name = &nodes->nodeNames[1];
        SceneNode* target = nodes->root->Find(name);
        if (target)
        {
            NodeVisitor visitor = { nodes, &target };
            FUN_1401b1c00(nodes->root, &visitor);
        }
    }
}
}   // namespace f4m_1401b14f0

// @f4 0x1401b15e0
namespace f4m_1401b15e0 {
class BSFixedString
{
public:
    ~BSFixedString();

    const void* pData;
};

class NiAVObject;
class NiNode;

struct NiObjectVTable
{
    void* objectFunctions[4];
    NiNode* (*IsNode)(NiAVObject*);
    void* sceneFunctions[53];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool InsertExtraData(NiExtraData* extra);

    const NiObjectVTable* vtable;
    unsigned char objectData[0x20];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    unsigned char localRotation[0x30];
    NiPoint3 localTranslate;
};

class NiNode : public NiAVObject {};
namespace BSConnectPoint
{
    class Parent
    {
    public:
        NiNode* FindParent(NiNode* root, const char* suffix, NiNode* alternateRoot) const;

        long refCount;
        BSFixedString parentName;
        BSFixedString name;
        float rotation[4];
        NiPoint3 position;
    };

    class Parents : public NiExtraData {};

    class ChildOrigin : public NiExtraData
    {
    public:
        void SetOrigin(NiNode* origin, bool weak);
    };
}

class KeywordElements : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    const BSFixedString& operator[](uint32_t index) const
    {
        return static_cast<const BSFixedString*>(data)[index];
    }
};

struct KeywordFunctionParameters
{
    KeywordElements elements;
};

class lambda_dc1c99aed9882c89044fb1299498e518
{
public:
    int operator()(NiAVObject* apObject) const;

    const KeywordFunctionParameters* parameters;
    NiAVObject** sourceNode;
};

extern BSFixedString DAT_146542bc0;
extern BSFixedString DAT_1458d4ac8;
extern const char DAT_142c4bb83[];

void FUN_141d67a30(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** result,
                   const BSFixedString& name, const char* suffix);
BSConnectPoint::ChildOrigin* FUN_1401b2030(void* memory);

// src: PC_PDB_2019 0x1401b15e0
int lambda_dc1c99aed9882c89044fb1299498e518::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {

        const BSConnectPoint::Parents* parents =
            static_cast<const BSConnectPoint::Parents*>(apObject->GetExtraData(DAT_146542bc0));
        if (parents)
        {
            const BSFixedString& targetName =
                parameters->elements.size > 2 ? parameters->elements[2] : DAT_1458d4ac8;
            BSConnectPoint::Parent* spparent;
            FUN_141d67a30(parents, &spparent, targetName, DAT_142c4bb83);
            if (spparent)
            {
                NiPoint3 position;
                position.x = spparent->position.x;
                position.y = spparent->position.y;
                position.z = spparent->position.z;
                (*sourceNode)->localTranslate = position;

                BSConnectPoint::Parent* connectPoint = spparent;
                NiNode* parent = connectPoint->FindParent(apObject->vtable->IsNode(apObject), nullptr, nullptr);
                if (parent)
                {
                    NiNode* origin = (*sourceNode)->parent;
                    bool weak = false;
                    for (NiNode* ancestor = parent; ancestor; ancestor = ancestor->parent)
                    {
                        if (ancestor == origin)
                        {
                            weak = true;
                            break;
                        }
                    }

                    BSConnectPoint::ChildOrigin* childOrigin;
                    void* memory = MemoryManager::Instance().Allocate(0x30, 0, false);
                    if (memory)
                    {
                        childOrigin = FUN_1401b2030(memory);
                        if (childOrigin)
                        childOrigin->IncRefCount();
                    }
                    else
                    {
                        childOrigin = nullptr;
                    }

                    childOrigin->SetOrigin(origin, weak);
                    (*sourceNode)->InsertExtraData(childOrigin);
                    parent->vtable->AttachChild(parent, *sourceNode, true);

                    if (childOrigin)
                    childOrigin->DecRefCount();
                }

                BSConnectPoint::Parent* releasing = spparent;
                if (releasing && _InterlockedDecrement(&releasing->refCount) == 0)
                {
                    releasing->name.~BSFixedString();
                    releasing->parentName.~BSFixedString();
                    MemoryManager::Instance().Deallocate(releasing, false);
                }
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401b15e0

// @f4 0x1401b17f0
namespace f4m_1401b17f0 {
// src: PDB 1.10.155 BGSKeywordFunc::RegisterFunctions
// Registers the "remapNode" function in the global keyword scatter table once.

struct KeywordFunctionParameters;
typedef void (*KeywordFunction)(const KeywordFunctionParameters* params);

struct NoOpPreviousValueFunctor {
    unsigned char unused;
};

extern "C" {
extern unsigned char DAT_1458d4ab0;         // registration flag
extern const char DAT_142c5cf10[];          // "remapNode"
extern unsigned char DAT_1436d94a0[];       // keyword scatter table
extern void* DAT_1436d94c0;                 // scatter table entries

BSFixedString* FUN_141b41d40(BSFixedString* self, const char* text);
void FUN_141b41e60(BSFixedString* self);
void FUN_141b10830(unsigned int* outCRC, uint64_t key, unsigned int initial);

void FUN_1401b14f0(const KeywordFunctionParameters* params);  // src: PDB 1.10.155 BGSKeywordFunc::RemapNode
bool FUN_1401b1a00(void* table, void* entries, unsigned int hash, const BSFixedString* key, KeywordFunction* value, NoOpPreviousValueFunctor* previousValueHandler);
void FUN_1401b28d0(void* table);
}

void FUN_1401b17f0()
{
    if (DAT_1458d4ab0 == 0)
    {
        NoOpPreviousValueFunctor arPreviousValueHandler;
        unsigned int aiCRC;
        KeywordFunction aValue = FUN_1401b14f0;
        BSFixedString keyStorage;
        BSFixedString* key = FUN_141b41d40(&keyStorage, DAT_142c5cf10);

        FUN_141b10830(&aiCRC, *(uint64_t*)key, 0);
        unsigned int hash = aiCRC;
        while (!FUN_1401b1a00(DAT_1436d94a0, DAT_1436d94c0, hash, key, &aValue, &arPreviousValueHandler))
            FUN_1401b28d0(DAT_1436d94a0);
        FUN_141b41e60(&keyStorage);
        DAT_1458d4ab0 = 1;
    }
}
}   // namespace f4m_1401b17f0

// @f4 0x1401b18d0
namespace f4m_1401b18d0 {
struct Object;

struct HashEntry
{
    Object* key;
    void* value;
    HashEntry* next;
};

struct ObjectTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t nextFree;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, Object* const& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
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
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_1401b18d0(HashEntry* buckets, uint32_t hash, Object* const& key, void*& value) const;
};

bool ObjectTable::FUN_1401b18d0(HashEntry* buckets, uint32_t hash, Object* const& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_1401b18d0

// @f4 0x1401b1940
namespace f4m_1401b1940 {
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

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1401b1940(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1401b1940

// @f4 0x1401b1a00
namespace f4m_1401b1a00 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b1a00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b1a00* m_next;     // 10

	ScatterEntry_1401b1a00(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b1a00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1401b2560(ScatterEntry_1401b1a00* a_entry, ScatterEntry_1401b1a00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b1a00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b1a00* m_eolPtr;   // 10

	ScatterEntry_1401b1a00* FUN_1401b2770(ScatterEntry_1401b1a00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b1a00* Find(ScatterEntry_1401b1a00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b1a00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1401b1a00(ScatterEntry_1401b1a00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b1a00::FUN_1401b1a00(ScatterEntry_1401b1a00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b1a00* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b1a00(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b1a00* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b1a00* freeEntry = FUN_1401b2770(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b1a00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1401b2560(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b1a00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b1a00), entry, sizeof(ScatterEntry_1401b1a00));
						prev->m_next = freeEntry;
						FUN_1401b2560(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1401b1a00

// @f4 0x1401b1b70
namespace f4m_1401b1b70 {
struct HashEntry;
struct EntryValue;
struct InsertResult;
struct HashTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void FUN_1401b28d0();
    bool FUN_1401b1a00(HashEntry* buckets, uint32_t hash, const uint64_t* key,
                      const EntryValue* value, InsertResult* result);
    void FUN_1401b1b70(const uint64_t* key, const EntryValue* value, InsertResult* result);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

void HashTable::FUN_1401b1b70(const uint64_t* key, const EntryValue* value, InsertResult* result)
{
    const uint32_t hash = HashKey(*key);
    while (!FUN_1401b1a00(entries, hash, key, value, result))
        FUN_1401b28d0();
}
}   // namespace f4m_1401b1b70

// @f4 0x1401b1c00
namespace f4m_1401b1c00 {
class BGSKeyword;
class NiNode;

void FUN_141b41e60(BSFixedString* string);

// src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class NiTransform {
public:
    float m_Rotate[12];                                  // 0x00, NiMatrix3
    NiPoint3 m_Translate;                                // 0x30
    float m_fScale;                                      // 0x3C
};

// src: PDB 1.10.155
class NiBound {
public:
    NiPoint3 m_kCenter;                                  // 0x00
    float m_fRadius;                                     // 0x0C
};

// src: PDB 1.10.155
class NiObject;
class NiCollisionObject;

// src: PDB 1.10.155
class NiObject : public NiRefObject {
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject {
public:
    virtual const void* GetRTTI() const;                 // 0x10
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;                          // 0x20

    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
    bool InsertExtraData(NiExtraData* apExtraData);                 // 0x141b97d50

    BSFixedString m_kName;                               // 0x10
    NiPointer<NiObject> m_spControllers;                 // 0x18
    void* pExtra;                                        // 0x20
};

// src: PDB 1.10.155
class NiAVObject : public NiObjectNET {
public:
    virtual void IsSwitchNode();                         // 0x28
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
    virtual void OnVisible();                            // 0x1c8

    NiNode* m_pkParent;                                  // 0x28
    NiTransform m_kLocal;                                // 0x30
    NiTransform m_kWorld;                                // 0x70
    NiBound m_kWorldBound;                               // 0xb0
    NiTransform m_kPreviousWorld;                        // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;    // 0x100
    uint64_t m_uFlags;                                   // 0x108
    uint64_t uiUserData;                                 // 0x110
    float fFadeAmount;                                   // 0x118
    uint8_t eMultType;                                   // 0x11c
    uint8_t cMeshLODFadingLevel;                         // 0x11d
    uint8_t ucCurrentMeshLODLevel;                       // 0x11e
    uint8_t ucPreviousMeshLODLevel;                      // 0x11f
};

// src: PDB 1.10.155
class NiTObjectArrayChildren {
public:
    unsigned int GetSize() const { return m_usSize; }

    const NiPointer<NiAVObject>& GetChildAtOffset(ptrdiff_t childOffset) const
    {
        const auto* children = reinterpret_cast<const char*>(m_pBase);
        return *reinterpret_cast<const NiPointer<NiAVObject>*>(children + childOffset);
    }

    virtual ~NiTObjectArrayChildren();                               // 0x00
    NiPointer<NiAVObject>* m_pBase;                      // 0x08
    uint16_t m_usMaxSize;                                // 0x10
    uint16_t m_usSize;                                   // 0x12
    uint16_t m_usESize;                                  // 0x14
    uint16_t m_usGrowBy;                                 // 0x16
};

// src: PDB 1.10.155
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstInsert);   // 0x1d0

    NiTObjectArrayChildren m_kChildren;                  // 0x120
    uint32_t DirtyState;                                 // 0x138
    float fMeshLODFadeAmount;                            // 0x13c
};

namespace BSConnectPoint
{
    // src: PC_PDB_2019
    class Parent {
    public:
        // src: reasoned from intrusive ownership of the connect point.
        void Release()
        {
            if (_InterlockedDecrement(&uiRefCount) == 0)
            {
                FUN_141b41e60(&Name);
                FUN_141b41e60(&ParentName);
                MemoryManager::Instance().Deallocate(this, false);
            }
        }

        long uiRefCount;
        BSFixedString ParentName;
        BSFixedString Name;
        float Rot[4];
        NiPoint3 Pos;
        float fScale;
    };

    // src: PC_PDB_2019
    class Parents : public NiExtraData {};

    // src: PC_PDB_2019
    class ChildOrigin : public NiExtraData {
    public:
        void SetOrigin(NiNode* apOrigin, bool abKeptBones);

        bool WeakOrigin;
        NiNode* pOrigin;
        uint32_t uiID;
        uint8_t cIndex;
        bool bKeptBones;
    };
}

BSConnectPoint::ChildOrigin* FUN_1401b2030(void* memory);
void FUN_141d67a30(const BSConnectPoint::Parents* parents, BSConnectPoint::Parent** match,
                   const BSFixedString& name, const char* source);

NiNode* FUN_141d670b0(const BSConnectPoint::Parent* parent, NiNode* root, const char* name, const char* parentName);

extern BSFixedString DAT_1458d4ac8; // src: PC_PDB_2019 sDefaultRemapTarget
extern BSFixedString DAT_146542bc0; // src: PDB 1.10.155 BSConnectPoint::Parents::TagS
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155
class BSScrapArrayString : public BSScrapArrayAllocator {
public:
    uint32_t iSize;                                      // 0x18
};

// src: PDB 1.10.155
class KeywordFunctionParameters {
public:
    BSScrapArrayString KeywordElementsA;                 // 0x00
    const BGSKeyword* rKeyword;                          // 0x20
    NiAVObject* p3D;                                     // 0x28
};

namespace BSVisit
{
    // src: PDB 1.10.155
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

// src: reasoned from the scenegraph remap
class RemapNodeVisitor {
public:
    const KeywordFunctionParameters& arParameters;
    NiAVObject*& psourceNode;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x1401b1c00
    template <>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder<RemapNodeVisitor>(NiAVObject* apAVObject,
                                                                         RemapNodeVisitor& visitor)
    {
        BSVisitControl control = kContinue;
        // Q14: The two phases share storage for the child count and the parent match.
        union {
            unsigned int childCount;
            BSConnectPoint::Parent* parentMatch;
        } phase;

        if (apAVObject)
        {
            if (NiNode* node = apAVObject->IsNode())
            {
                unsigned int child = 0;
                const unsigned int count = node->m_kChildren.GetSize();
                phase.childCount = count;
                if (count)
                {
                    // Q14: Track the array displacement alongside the child index.
                    ptrdiff_t childOffset = 0;
                    for (; child < phase.childCount && control != kStop;
                         ++child, childOffset += sizeof(NiPointer<NiAVObject>))
                    {
                        control = TraverseScenegraphAVObjectsPostOrder(
                            node->m_kChildren.GetChildAtOffset(childOffset), visitor);
                    }
                    if (control == kStop)
                        goto traversalDone;
                }
            }

            auto* parents = static_cast<BSConnectPoint::Parents*>(apAVObject->GetExtraData(DAT_146542bc0));
            if (!parents)
                goto noMatch;

            const BSFixedString& remapTarget =
                visitor.arParameters.KeywordElementsA.iSize > 2
                    ? static_cast<const BSFixedString*>(visitor.arParameters.KeywordElementsA.data)[2]
                    : DAT_1458d4ac8;
            typedef BSConnectPoint::Parent* ParentMatch;
            ParentMatch* match = new (&phase.parentMatch) ParentMatch;
            FUN_141d67a30(parents, match, remapTarget, DAT_142c4bb83);
            if (!*match)
                goto noMatch;

            const NiPoint3 position = { (*match)->Pos.x, (*match)->Pos.y, (*match)->Pos.z };
            NiPoint3& translation = visitor.psourceNode->m_kLocal.m_Translate;
            translation.x = position.x;
            translation.y = position.y;
            translation.z = position.z;

            const BSConnectPoint::Parent* parent = *match;
            NiNode* originNode = FUN_141d670b0(parent, apAVObject->IsNode(), nullptr, nullptr);
            if (originNode)
            {
                bool attachedToSource = false;
                NiNode* sourceParent = visitor.psourceNode->m_pkParent;
                for (NiNode* ancestor = originNode; ancestor; ancestor = ancestor->m_pkParent)
                {
                    if (ancestor == sourceParent)
                    {
                        attachedToSource = true;
                        break;
                    }
                }
                BSConnectPoint::ChildOrigin* childOrigin = nullptr;
                void* memory = MemoryManager::Instance().Allocate(sizeof(BSConnectPoint::ChildOrigin), 0, false);
                if (memory)
                {
                    childOrigin = FUN_1401b2030(memory);
                    if (childOrigin)
                        childOrigin->IncRefCount();
                }
                childOrigin->SetOrigin(sourceParent, attachedToSource);
                visitor.psourceNode->InsertExtraData(childOrigin);
                originNode->AttachChild(visitor.psourceNode, true);
                if (childOrigin)
                    childOrigin->DecRefCount();
            }
            if (BSConnectPoint::Parent* matchedParent = *match)
                matchedParent->Release();
            control = kStop;
            goto traversalDone;
        }
        goto traversalDone;

    noMatch:
        control = kContinue;
    traversalDone:
        return control;
    }
}
}   // namespace f4m_1401b1c00

// @f4 0x1401b1e70
namespace f4m_1401b1e70 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b1e70 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b1e70* FUN_1401b1e70();
};

extern void FUN_141b10d00(void*);

Cls1401b1e70* Cls1401b1e70::FUN_1401b1e70()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1401b1e70

// @f4 0x1401b1ea0
namespace f4m_1401b1ea0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b1ea0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b1ea0* FUN_1401b1ea0();
};

extern void FUN_141b10d00(void*);

Cls1401b1ea0* Cls1401b1ea0::FUN_1401b1ea0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1401b1ea0

// @f4 0x1401b1f70
namespace f4m_1401b1f70 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1401b1f70(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b1f70

// @f4 0x1401b1fa0
namespace f4m_1401b1fa0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1401b1fa0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1401b1fa0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b1fa0
