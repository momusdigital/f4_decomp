// src/f4staging/f4blk_140170000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <new>

// @f4 0x140175060
namespace f4m_140175060 {
// Tells whether the sub-object holds a resolvable resource.  src: reasoned name
extern "C" int32_t FUN_141b42170(void* resource);
// Finds the object for the resource.  src: reasoned name
extern "C" void* FUN_141c93980(void* owner, void* resource, bool lookup, bool create);

// The resource state carried at 0x40.  src: reasoned name
struct ResourceState {
    uint8_t bytes[0x10];
};

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x20 / 8];
    void* (*acquire)(Object*);  // 0x20
};

// The object returned by the lookup.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The owner of the resource.  src: reasoned name
struct Owner {
    uint8_t pad000[0x08];
    void* resourceOwner;  // 0x08
    uint8_t pad010[0x30];
    ResourceState state;  // 0x40
};

// Resolves the object for the owner's state and acquires it.  src: reasoned name
void* FUN_140175060(Owner* self)
{
    if (FUN_141b42170(&self->state) != 0) {
        bool flag = true;
        Object* object = (Object*)FUN_141c93980(self->resourceOwner, &self->state, flag, flag);
        if (object != NULL)
            return object->vtable->acquire(object);
        return self->resourceOwner;
    }

    return NULL;
}
}   // namespace f4m_140175060

// @f4 0x1401750e0
namespace f4m_1401750e0 {
extern "C" char DAT_145c08db0;

struct Entry
{
    char pad000[0x88];
    void* m_p88;
};

struct Owner
{
    char pad000[0x148];
    char* m_pTable;
};

struct Self
{
    Owner* m_p0;
    int m_iIndex;
};

char* FUN_1401750e0(Self* self)
{
    Owner* p = self->m_p0;
    if (p != NULL)
    {
        int index = self->m_iIndex;
        if (index >= 0)
        {
            Entry* e = (Entry*)(p->m_pTable + (long long)index * 0xA0);
            return e->m_p88 != NULL ? (char*)e->m_p88 + 0x70 : (char*)e + 0x40;
        }
        return (char*)p + 0x70;
    }
    return &DAT_145c08db0;
}
}   // namespace f4m_1401750e0

// @f4 0x140175130
namespace f4m_140175130 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140175130(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140175130

// @f4 0x1401751c0
namespace f4m_1401751c0 {
extern int DAT_1458d4554;
extern int DAT_1458d4570;
extern unsigned char DAT_142c5abf8[];
extern unsigned char DAT_1436d8054[];
extern unsigned char DAT_1458d44c8[];
extern void* DAT_1458d4538;
extern void* DAT_1458d454c;
extern void* DAT_1458d4558;
extern void* DAT_1458d4568;
void FUN_141cc0b30(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b58840();

void FUN_1401751c0()
{
    if ((DAT_1458d4570 & 1) == 0)
    {
        DAT_1458d4570 = DAT_1458d4570 | 1;
        DAT_1458d454c = 0;
        DAT_1458d4538 = DAT_142c5abf8;
        DAT_1458d4554 = 0;
        DAT_1458d4568 = 0;
        DAT_1458d4558 = DAT_1436d8054;
        FUN_142936bcc(FUN_142b58840);
    }
    FUN_141cc0b30(DAT_1458d44c8, &DAT_1458d4538);
}
}   // namespace f4m_1401751c0

// @f4 0x140175230
namespace f4m_140175230 {
// src: PC_PDB_2019 0x140175230
// BGSMultiTechniqueAttach::IsValidMultiAttach
//
// A multi attach is valid when the parent node of the object being attached
// carries the attach tag with value 1 and every child under that parent also
// carries the tag.

class BSFixedString;
class NiNode;

class NiObjectNET {
public:
    virtual void unk00();
    virtual void unk08();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void unk10();
    virtual void unk18();
    virtual NiNode* GetNiNode();   // +0x20
};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;   // +0x18
};

class NiNode : public NiAVObject {
public:
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    NiNode* parent;      // +0x28
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;   // +0x128
    uint16_t maxChildren;    // +0x130
    uint16_t childCount;     // +0x132
};

struct RefAttachTechniqueInput {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    NiAVObject* object;      // +0x10
    uint32_t attach;         // +0x18
    uint32_t unk1c;          // +0x1c
};

extern BSFixedString DAT_1458d44a0;

class BGSMultiTechniqueAttach {
public:
    static bool IsValidMultiAttach(RefAttachTechniqueInput& arData);
};

bool BGSMultiTechniqueAttach::IsValidMultiAttach(RefAttachTechniqueInput& arData)
{
    NiAVObject* pObject = arData.object;
    NiNode* pParent = pObject ? pObject->GetNiNode() : nullptr;
    bool bValid = pParent != nullptr;
    if (pParent)
    {
        NiIntegerExtraData* pExtra = (NiIntegerExtraData*)pParent->GetExtraData(DAT_1458d44a0);
        if (pExtra->value != 1)
            bValid = false;
        for (uint32_t i = 0; bValid && i < pParent->childCount; ++i)
        {
            NiAVObject* pChild = pParent->children[i];
            if (pChild)
            {
                if (!pChild->GetExtraData(DAT_1458d44a0))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}   // namespace f4m_140175230

// @f4 0x140175300
namespace f4m_140175300 {
// Does nothing (an empty override or callback).
void FUN_140175300()
{
}
}   // namespace f4m_140175300

// @f4 0x140175310
namespace f4m_140175310 {
// Does nothing (an empty override or callback).
void FUN_140175310()
{
}
}   // namespace f4m_140175310

// @f4 0x140175620
namespace f4m_140175620 {
uint64_t FUN_141d70a50(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint8_t, uint64_t);

uint8_t FUN_140175620(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        FUN_141d70a50(value1, value3, 1, 0, value2, 0, 0);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140175620

// @f4 0x140175660
namespace f4m_140175660 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct OwnerInfo;
struct OwnerObj {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual OwnerInfo* GetInfo();
};
struct SourceT { void* f0; void* f8; OwnerObj* owner; };

bool FUN_140175230(void* src);
void FUN_141b10fd0(void* p);
void FUN_141b10d00(void* p);
void FUN_140175320(void* obj, void* src);
void FUN_140174bd0(void* obj, void* src);

bool FUN_140175660(void* ctx, void** out, SourceT* src)
{
    if (FUN_140175230(src)) {
        void* obj = HeapAllocate(0x18);
        if (obj) {
            FUN_141b10fd0(obj);
            FUN_141b10d00((char*)obj + 0x10);
        } else {
            obj = 0;
        }
        *out = obj;
        FUN_140175320(obj, src);
        FUN_140174bd0(*out, src);
    }
    OwnerInfo* info = src->owner->GetInfo();
    return *(uint16_t*)((char*)info + 0x134) == 0;
}
}   // namespace f4m_140175660

// @f4 0x140175720
namespace f4m_140175720 {
struct NiAVObject {  // src: RTTI
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual NiAVObject* IsNode() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void AttachChild(NiAVObject* child, bool firstAvail) = 0;
};

uint32_t FUN_141b42170(const BSFixedString* str);
NiAVObject* FUN_141c93980(NiAVObject* root, const BSFixedString* name, bool recursive, bool check);
void FUN_1428201b0(NiAVObject* obj);

struct AttachContext {  // src: reasoned
    uint64_t unk00;
    NiAVObject* rootNode;
    NiAVObject* childNode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString nodeName;
};

namespace AttachPolicy {
    class BGSNamedNodeAttach {  // src: RTTI
    public:
        virtual void v00() {}
        virtual bool FUN_140175720(const AttachContext& ctx);  // src: RTTI
    };

    bool BGSNamedNodeAttach::FUN_140175720(const AttachContext& ctx) {
        if (FUN_141b42170(&ctx.nodeName)) {
            NiAVObject* found = FUN_141c93980(ctx.rootNode, &ctx.nodeName, true, true);
            NiAVObject* targetNode = found ? found->IsNode() : ctx.rootNode;
            if (targetNode) {
                NiAVObject* child = ctx.childNode;
                targetNode->AttachChild(child, true);
                FUN_1428201b0(child);
                return true;
            }
        }
        return false;
    }
}
}   // namespace f4m_140175720

// @f4 0x1401757a0
namespace f4m_1401757a0 {
void FUN_141cc1e40(void*, void*);

void FUN_1401757a0(void* first, void* second)
{
    FUN_141cc1e40(second, second);
}
}   // namespace f4m_1401757a0

// @f4 0x1401757b0
namespace f4m_1401757b0 {
struct ParticleEmitter;

template <class T>
struct EmitterArray_1401757b0 : public BSTArrayHeapAllocator
{
    uint32_t push_back(const T& value)
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff)
            new ((T*)data + index) T(value);
        return index;
    }

    BSTArrayBase base;      // 0x10
};

// BGSParticleArrayAttach::CollectEmitterPolicy, virtual function slot 1 (src: vtable).
struct CollectEmitterPolicy_1401757b0
{
    void* vtable;                                       // 0x00
    EmitterArray_1401757b0<ParticleEmitter*> emitters;  // 0x08
};

void FUN_1401757b0(CollectEmitterPolicy_1401757b0* policy, ParticleEmitter* emitter)
{
    policy->emitters.push_back(emitter);
}
}   // namespace f4m_1401757b0

// @f4 0x140175810
namespace f4m_140175810 {
struct Attached_140175810
{
    char pad00[0x10];
    void* node;             // 0x10
    char pad18[0x30 - 0x18];
    void* geometry;         // 0x30
};

void FUN_141d70d60(void* node, bool flag, void* extra) throw();

namespace BGSHavokGeometryAttach
{
    class DetachPolicy
    {
    public:
        virtual void v0();
        virtual bool FUN_140175810(Attached_140175810* object);
    };

    bool DetachPolicy::FUN_140175810(Attached_140175810* object)
    {
        if (object->geometry)
        {
            FUN_141d70d60(object->node, true, 0);
            return true;
        }
        return false;
    }
}
}   // namespace f4m_140175810

// @f4 0x140175a40
namespace f4m_140175a40 {
class NiNode;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
};

class NiNode;

class AttachTarget
{
public:
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07();
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual void w47();
    virtual void w48();
    virtual void w49();
    virtual void w50();
    virtual void w51();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual void w58();
    virtual void w59();
    virtual void w60();
    virtual void Attach(void* arg);       // slot 61
};

namespace BSUtilitiesNs {}
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b) throw();
};

struct AttachTechniqueInput
{
    void* vptr;
    AttachTarget* pRoot;        // 0x08
    void* pArg;                 // 0x10
    char pad18[0x40 - 0x18];
};

struct RefAttachTechniqueInput : public AttachTechniqueInput
{
    BSFixedString TechniqueSuffix;      // 0x40
};

class ActionPolicy
{
public:
    virtual bool Process0(RefAttachTechniqueInput& arData);
    virtual bool Process(RefAttachTechniqueInput& arData);
};

class BGSNamedNodeAttach
{
public:
    class DetachPolicy : public ActionPolicy
    {
    public:
        virtual bool Process(RefAttachTechniqueInput& arData);
    };
};

// src: PC_PDB_2019 0x140175a40
bool BGSNamedNodeAttach::DetachPolicy::Process(RefAttachTechniqueInput& arData)
{
    bool result = false;
    if (arData.TechniqueSuffix.QLength() != 0)
    {
        NiAVObject* node = BSUtilities::GetObjectByName((NiAVObject*)arData.pRoot, arData.TechniqueSuffix, true, true);
        AttachTarget* target = node ? (AttachTarget*)node->GetAsNiNode() : arData.pRoot;
        if (target)
        {
            target->Attach(arData.pArg);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140175a40

// @f4 0x140175c20
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140175c20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140175e90(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140175c20(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140175e90(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140175c20
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140175d50
namespace f4m_140175d50 {
struct UnkTable_140175d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140175d50
{
    uint64_t unk00;
    UnkTable_140175d50 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140172830(UnkTable_140175d50* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140175d50(UnkOwner_140175d50* owner, uint64_t* key)
{
    UnkTable_140175d50* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140172830(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140175d50

// @f4 0x140175da0
namespace f4m_140175da0 {
uintptr_t FUN_140172830(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140175da0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140172830(self, a, b, c, scratch);
}
}   // namespace f4m_140175da0

// @f4 0x140175dc0
namespace f4m_140175dc0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_140172830(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140175dc0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_140172830(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140175dc0

// @f4 0x140175e10
namespace f4m_140175e10 {
// src: PC_PDB_2019 0x140175e10
// void BGSParticleArrayAttach::CollectEmitterPolicy::Reset() (Shared/Misc/BGSAttachTechniques.cpp), virtual slot 2:
// forgets every collected emitter and frees the list.

class BSPSysArrayEmitter;

// The collected emitters (BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>).
struct EmitterArray140175e10 : BSTArrayHeapAllocator, BSTArrayBase
{
    BSPSysArrayEmitter*& operator[](uint32_t auiIndex) { return ((BSPSysArrayEmitter**)data)[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BGSParticleArrayAttach)
class BGSParticleArrayAttach
{
public:
    // src: PC_PDB_2019 (BGSParticleArrayAttach::EmitterPolicy)
    class EmitterPolicy
    {
    public:
        virtual ~EmitterPolicy();
        virtual void Collect(BSPSysArrayEmitter* apEmitter);
        virtual void Reset();   // slot 2
    };

    // src: PC_PDB_2019 (BGSParticleArrayAttach::CollectEmitterPolicy)
    class CollectEmitterPolicy : public EmitterPolicy
    {
    public:
        virtual void Reset();

        EmitterArray140175e10 EmittersA;   // 08
    };
};

void BGSParticleArrayAttach::CollectEmitterPolicy::Reset()
{
    for (uint32_t i = 0; i < EmittersA.size; ++i)
        EmittersA[i] = 0;
    EmittersA.Clear(true);
}
}   // namespace f4m_140175e10

// @f4 0x140175e70
namespace f4m_140175e70 {
// Does nothing (an empty override or callback).
void FUN_140175e70()
{
}
}   // namespace f4m_140175e70

// @f4 0x140175e80
namespace f4m_140175e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140175fe0(void*);

void FUN_140175e80(Object* apArg1)
{
    FUN_140175fe0(&apArg1->m8);
}
}   // namespace f4m_140175e80

// @f4 0x140175e90
namespace f4m_140175e90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140174fe0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140175e90(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140174fe0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140175e90

// @f4 0x140175fe0
namespace f4m_140175fe0 {
struct HashMap_140175fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140172d20(HashMap_140175fe0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140175c20(HashMap_140175fe0* map);

void FUN_140175fe0(HashMap_140175fe0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140172d20(map, map->entries, keyHash, key, value, &result))
        FUN_140175c20(map);
}
}   // namespace f4m_140175fe0
