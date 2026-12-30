// src/f4staging/f4blk_1402b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x1402b3020
namespace f4m_1402b3020 {
void* FUN_141b97a10(void* object, const void* typeInfo);
void FUN_1402ad560(void* owner, uint32_t index);
extern uint8_t DAT_1458e29e8;

int FUN_1402b3020(void* unused, void* object)
{
    void* owner = 0;
    if (object != 0) {
        owner = FUN_141b97a10(object, &DAT_1458e29e8);
        if (owner != 0) {
            for (uint32_t i = 0; i < 16; i++) {
                FUN_1402ad560(owner, i);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b3020

// @f4 0x1402b3090
namespace f4m_1402b3090 {
struct ExtraKey;
extern ExtraKey DAT_1458e29e8;

struct ExtraBlock;
ExtraBlock* FUN_141b97a10(void* object, const ExtraKey* key);
void FUN_1402ad560(ExtraBlock* block, uint32_t slot);

// Resets all 16 slots of the object's extra block, if it has one.
uint32_t FUN_1402b3090(void* object) {
    if (object) {
        ExtraBlock* block = FUN_141b97a10(object, &DAT_1458e29e8);
        if (block) {
            for (uint32_t i = 0; i < 16; ++i) {
                FUN_1402ad560(block, i);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b3090

// @f4 0x1402b3120
namespace f4m_1402b3120 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Object_1402b3120;
void FUN_1402b2e40(uint32_t* key, Object_1402b3120* object);
void FUN_1402bce10(Object_1402b3120* object);

struct Object_1402b3120
{
    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

int FUN_1402b3120(void* unused, uint32_t* key, Object_1402b3120* object)
{
    uint32_t copy = *key;
    FUN_1402b2e40(&copy, object);
    if (object)
    {
        FUN_1402bce10(object);
        Object_1402b3120::operator delete(object);
    }
    return true;
}
}   // namespace f4m_1402b3120

// @f4 0x1402b31a0
namespace f4m_1402b31a0 {
uint64_t FUN_141d14e40(uint64_t, uint64_t);

extern unsigned char DAT_1461e0900[];

bool FUN_1402b31a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    const uint64_t callResult1 = FUN_141d14e40(reinterpret_cast<uintptr_t>(DAT_1461e0900), value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(static_cast<uint8_t>(callResult1));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    return value6 == 0;
}
}   // namespace f4m_1402b31a0

// @f4 0x1402b3200
namespace f4m_1402b3200 {
extern "C" void* FUN_141b97a10(void* self, void* key);
extern "C" void* DAT_1458e2a00;

struct Cls_1402b3200 {
    void** unk00;
    uint8_t* unk08;
};

struct Inner_1402b3200 {
    uint8_t unk00[0x8c];
    uint32_t unk8c;
};

struct Found_1402b3200 {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

struct RefCounted_1402b3200 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_1402b3200(Cls_1402b3200* self, void* obj)
{
    void* found = FUN_141b97a10(obj, &DAT_1458e2a00);
    if (found != nullptr) {
        Inner_1402b3200* inner = reinterpret_cast<Inner_1402b3200*>(self->unk08);
        if (reinterpret_cast<Found_1402b3200*>(found)->unk18 == inner->unk8c) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* newPtr = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void** slot = self->unk00;
            void* oldPtr = *slot;
            if (oldPtr != newPtr) {
                if (newPtr != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_1402b3200*>(newPtr)->refCount);
                }
                *slot = newPtr;
                if (oldPtr != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1402b3200*>(oldPtr)->refCount) == 0) {
                        void** vtbl2 = *reinterpret_cast<void***>(oldPtr);
                        reinterpret_cast<void(*)(void*)>(vtbl2[1])(oldPtr);
                    }
                }
            }
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1402b3200

// @f4 0x1402b3290
namespace f4m_1402b3290 {
extern "C" void FUN_1402ad390(void* self);
extern "C" void FUN_1402ad440(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1402b3290 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1402b3290 {
    uint8_t unk00[0x1f0];
    void* unk_1f0;
};

extern "C" int FUN_1402b3290(void* self, Cls_1402b3290* obj)
{
    FUN_1402ad390(obj);
    FUN_1402ad440(obj);

    void* p = obj->unk_1f0;
    if (p != nullptr) {
        obj->unk_1f0 = nullptr;
        RefCounted_1402b3290* rc = reinterpret_cast<RefCounted_1402b3290*>(reinterpret_cast<uint8_t*>(p) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p);
        }
    }

    void* q = obj->unk_1f0;
    if (q != nullptr) {
        RefCounted_1402b3290* rc = reinterpret_cast<RefCounted_1402b3290*>(reinterpret_cast<uint8_t*>(q) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
        }
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    return 1;
}
}   // namespace f4m_1402b3290

// @f4 0x1402b3360
namespace f4m_1402b3360 {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item_1402b3360;
struct Inner_1402b3360
{
    void* cap;
};
extern "C" int FUN_1402b3580(Inner_1402b3360* self, Item_1402b3360** apItem);
struct ItemArray_1402b3360
{
    uint8_t pad[0x10];
    Item_1402b3360** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry_1402b3360
{
    uint8_t pad[0x140];
    ItemArray_1402b3360* skin;
};
struct Outer_1402b3360
{
    void* cap;
};
int FUN_1402b3360(Outer_1402b3360* self, Geometry_1402b3360* apGeoemtry)
{
    ItemArray_1402b3360* skin = apGeoemtry->skin;
    if (skin) {
        Inner_1402b3360 fn = { self->cap };
        Item_1402b3360** it = skin->count == 0 ? 0 : skin->data;
        Item_1402b3360** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (FUN_1402b3580(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace f4m_1402b3360

// @f4 0x1402b33f0
namespace f4m_1402b33f0 {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item_1402b3360;
struct Inner_1402b3360
{
    void* cap;
};
extern "C" int FUN_1402b36f0(Inner_1402b3360* self, Item_1402b3360** apItem);
struct ItemArray_1402b3360
{
    uint8_t pad[0x10];
    Item_1402b3360** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry_1402b3360
{
    uint8_t pad[0x140];
    ItemArray_1402b3360* skin;
};
struct Outer_1402b3360
{
    void* cap;
};
int FUN_1402b33f0(Outer_1402b3360* self, Geometry_1402b3360* apGeoemtry)
{
    ItemArray_1402b3360* skin = apGeoemtry->skin;
    if (skin) {
        Inner_1402b3360 fn = { self->cap };
        Item_1402b3360** it = skin->count == 0 ? 0 : skin->data;
        Item_1402b3360** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (FUN_1402b36f0(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace f4m_1402b33f0

// @f4 0x1402b3490
namespace f4m_1402b3490 {
struct SceneObject;
struct SceneAttachment;
struct AttachmentEntry;
struct AttachmentValue;
struct ObjectUpdate;

struct AttachmentList
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    AttachmentEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FixedString
{
    const char* text;
};

extern FixedString DAT_146723118;

AttachmentList* FUN_141b97a10(SceneObject* object, const FixedString& name);
void FUN_14283a5c0(AttachmentList* list, uint32_t index, AttachmentValue* value);
void FUN_1402b1c20(SceneObject* object, ObjectUpdate* update);

struct ObjectAttachmentVisitor
{
    AttachmentValue* const* value;
    ObjectUpdate* const* update;

    uint32_t FUN_1402b3490(SceneObject* object) const;
};

uint32_t ObjectAttachmentVisitor::FUN_1402b3490(SceneObject* object) const
{
    AttachmentList* attachments = FUN_141b97a10(object, DAT_146723118);
    if (attachments && attachments->count > 0)
    {
        FUN_14283a5c0(attachments, 0, *value);
    }

    FUN_1402b1c20(object, *update);
    return 0;
}
}   // namespace f4m_1402b3490

// @f4 0x1402b3510
namespace f4m_1402b3510 {
// One geometry of a dismemberment pass together with the skin part it belongs to.
// src: reasoned
struct DismemberGeometryPair {
    void* geometry;  // 0
    void* skinPart;  // 8
};

// BSDismember::BSShaderDismembermentExtraData: the hit blades of a severed shape.
// src: PDB 1.10.155
struct BSShaderDismembermentExtraData : NiExtraData {
    void* kHitData;             // 0x18, heap block
    uint32_t kHitDataCapacity;  // 0x20
    uint32_t pad24;             // 0x24
    uint32_t kHitDataSize;      // 0x28
    bool bSeveredLimb;          // 0x2C
};

extern const unsigned char DAT_146723118[];

void* FUN_141b97a10(void* object, const void* tag);
void FUN_14283a5c0(void* extraData, uint32_t index, void* bone);
void FUN_1402b1c20(void* geometry, void* skinPart);

int FUN_1402b3510(DismemberGeometryPair* pair, void* shape)
{
    BSShaderDismembermentExtraData* extraData =
        (BSShaderDismembermentExtraData*)FUN_141b97a10(shape, DAT_146723118);
    if (extraData != nullptr && extraData->kHitDataSize > 0)
        FUN_14283a5c0(extraData, 0, *(void**)pair->geometry);
    FUN_1402b1c20(shape, *(void**)pair->skinPart);
    return 0;
}
}   // namespace f4m_1402b3510

// @f4 0x1402b3580
namespace f4m_1402b3580 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int FUN_1402b3580(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void FUN_1402b9c50(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);
void FUN_141b41d40(void*, void*);
void FUN_141b41d70(void*, void*);
void FUN_141b41e60(void*);

int Object2::FUN_1402b3580(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = FUN_141b138a0(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        FUN_141b41d40(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        FUN_1402b9c50(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = FUN_141b138a0(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            FUN_141b41d70(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        FUN_141b41e60(&tmp2);
    }
    return 1u;
}
}   // namespace f4m_1402b3580

// @f4 0x1402b36f0
namespace f4m_1402b36f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int FUN_1402b36f0(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void FUN_1402b9c50(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);
void FUN_141b41d40(void*, void*);
void FUN_141b41d70(void*, void*);
void FUN_141b41e60(void*);

int Object2::FUN_1402b36f0(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = FUN_141b138a0(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        FUN_141b41d40(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        FUN_1402b9c50(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = FUN_141b138a0(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            FUN_141b41d70(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        FUN_141b41e60(&tmp2);
    }
    return 1u;
}
}   // namespace f4m_1402b36f0

// @f4 0x1402b3870
namespace f4m_1402b3870 {
extern unsigned char DAT_145c08f18[];
void FUN_1402baef0(__int64, __int64);
unsigned char FUN_140d9cc00(__int64, __int64, int);

struct FilterFlag
{
    uint8_t value;
};

int FUN_1402b3870(__int64 arg1, __int64 arg2)
{
    __int64 vtable;
    __int64 target;
    __int64 self;
    __int64 objVtable;
    __int64 obj;
    __int64 virtualResult;
    __int64 tagAddress;
    __int64 field10;
    __int64 targetCopy;
    __int64 limbNode;
    __int64 field8;
    unsigned int limbIndex;
    __int64 actor;
    unsigned char skinned;
    __int64 flagAddress;
    __int64 targetForCall;
    FilterFlag flag;
    unsigned int result;

    vtable = *(__int64*)arg1;
    target = arg2;
    self = arg1;
    if (arg2 != *(__int64*)((char*)vtable + 80)) {
        if (arg2 != 0) {
            objVtable = *(__int64*)arg2;
            obj = arg2;
            virtualResult = ((__int64 (*)(__int64))(*(__int64*)((char*)objVtable + 16)))(obj);
            tagAddress = (__int64)DAT_145c08f18;
            if (virtualResult == tagAddress) goto done;
        }
        field10 = *(__int64*)((char*)self + 16);
        targetCopy = target;
        limbNode = *(__int64*)field10;
        field8 = *(__int64*)((char*)self + 8);
        limbIndex = *(unsigned char*)((char*)limbNode + 288);
        actor = *(__int64*)field8;
        skinned = (unsigned char)FUN_140d9cc00(actor, targetCopy, (int)limbIndex);
        if (skinned != 0) {
            flagAddress = (__int64)&flag;
            targetForCall = target;
            flag = FilterFlag();
            FUN_1402baef0(targetForCall, flagAddress);
        }
    }
done:
    result = 1;
    return (int)result;
}
}   // namespace f4m_1402b3870

// @f4 0x1402b3900
namespace f4m_1402b3900 {
struct Frame {
    __int64 pad0[3]; // +0x0
    volatile int count; // +0x18
};
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void FUN_1402b98e0(__int64, __int64, __int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 FUN_141b138a0(__int64, int);

int FUN_1402b3900(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v_lh3;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    int v_lh1;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1053;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1096;
    char v_lh0;
    __int64 t2;
    int t4;
    __int64 t22;
    int t24;
    __int64 t26;
    int t28;
    __int64 t32;
    int t34;
    v_lh3 = (__int64)((__int64)(a1));
    if ((__int64)(a1) != (__int64)0) {
        t2 = (__int64)((__int64)&*(int*)((char*)((__int64)(a1)) + 8));
        t4 = (int)_InterlockedIncrement((long*)(t2));
    }
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    if ((__int64)*(__int64*)((char*)(v1004) + 16) == v1005) {
        v1006 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)(*(__int64*)((char*)(v1006) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1007);
        } else {
            v1008 = (unsigned int)((int)128);
            v1009 = (__int64)(v1004);
            v1014 = (__int64)FUN_141b138a0((__int64)(v1009), (int)((int)(v1008)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1006 = (__int64)(v1014);
        }
        *(int*)((char*)(v1006) + 104) = (int)((unsigned int)(v1005));
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1006);
        *(__int64*)((char*)(v1006) + 48) = (__int64)(v1005);
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1024 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1024);
    v1025 = (__int64)((__int64)&lframe + (__int64)16);
    v1026 = (__int64)((__int64)&lframe);
    v1027 = (__int64)((__int64)&v_lh3);
    v1028 = (__int64)((__int64)&v_lh1);
    v1029 = (__int64)((__int64)&v_lh3);
    v1030 = (__int64)(v1023);
    v1031 = (__int64)(v1004);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1005);
    v_lh1 = (int)((unsigned int)(v1005));
    *(int*)((char*)((__int64)&lframe) + 24) = (int)((int)1);
    FUN_1402b98e0((__int64)(v1031), (__int64)(v1030), (__int64)(v1028), (__int64)(v1026), (__int64)(v1029), (__int64)(v1027), (__int64)(v1025), (unsigned char)((unsigned char)(v1005)));
    if (v_lh1 != (int)((unsigned int)(v1005))) {
        v1045 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1045 != (__int64)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1045) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1046);
        } else {
            v1047 = (unsigned int)((int)128);
            v1048 = (__int64)(v1004);
            v1053 = (__int64)FUN_141b138a0((__int64)(v1048), (int)((int)(v1047)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1045 = (__int64)(v1053);
        }
        *(int*)((char*)(v1045) + 104) = (int)((int)1);
        *(__int64*)((char*)(v1045) + 48) = (__int64)(v1023);
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        *(__int64*)((char*)(v1045)) = (__int64)(v1062);
        v1063 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1063 != (__int64)0) {
            t22 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t24 = (int)_InterlockedIncrement((long*)(t22));
        }
        *(__int64*)((char*)(v1045)) = (__int64)(v1063);
        v1064 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        *(__int64*)((char*)(v1045) + 56) = (__int64)(v1064);
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1045);
    }
    v1065 = (unsigned int)(lframe.count);
    v1066 = (((__int64*)&lframe)[0]);
    *(int*)((char*)(v1004) + 8) += (int)(v1065);
    if (v1066 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1067 = (__int64)(*(__int64*)((char*)(v1066)));
            ((vc0*)(v1066))->s1();
        }
    }
    v1081 = (__int64)(v_lh3);
    if (v1081 != (__int64)0) {
        t32 = (__int64)((__int64)&*(int*)((char*)(v1081) + 8));
        t34 = (int)_InterlockedDecrement((long*)(t32));
        if (t34 == (int)0) {
            v1082 = (__int64)(*(__int64*)((char*)(v1081)));
            ((vc1*)(v1081))->s1();
        }
    }
    v1096 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1096));
}
}   // namespace f4m_1402b3900

// @f4 0x1402b3a70
namespace f4m_1402b3a70 {
struct Context;
struct Part;
void FUN_141bb3570(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;
};

// Handles the owner's part, if any; continues with 0.
int FUN_1402b3a70(Context* context, Owner* owner)
{
    if (owner->part)
        FUN_141bb3570(owner->part);
    return 0;
}
}   // namespace f4m_1402b3a70

// @f4 0x1402b3aa0
namespace f4m_1402b3aa0 {
struct Part;
void FUN_141bb3570(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;

    int FUN_1402b3aa0();
};

// Handles the part, if any.
int Owner::FUN_1402b3aa0()
{
    if (part)
        FUN_141bb3570(part);
    return 0;
}
}   // namespace f4m_1402b3aa0
