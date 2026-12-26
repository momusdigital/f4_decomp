// src/f4staging/f4blk_141400000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x14140d630
namespace f4m_14140d630 {
// Vtables and constant data used by the keyword-remove bindings.
extern const unsigned char DAT_142d8dce0[];
extern const unsigned char DAT_142da6e10[];
extern const unsigned char DAT_142da6e28[];
extern const char DAT_142da9190[];       // "Cannot remove a None keyword"
extern const unsigned char DAT_142db0ee8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void FUN_1400899e0(void* pExtraList, const void* pKeyword, bool bFlag);
void FUN_1403f71a0(void* pRef);
void FUN_1403fb460(void* pContainer, void* pCompare, void* pWrite, bool bFlag);
void FUN_141b0f450(void* pBuffer, unsigned* pFence);
void* FUN_141b0e470(void* pBuffer);
void* FUN_141b13f70(void* pHeap, size_t nBytes, size_t nAlign);
void FUN_141b41ca0(void* pString);
void FUN_141b41e60(void* pString);
void FUN_14270a120(void* pError);
void FUN_14270a140(void* pError);
}

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad[0x100];
    void* pExtraDataList;
};

// src: PDB 1.10.155
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};

// src: PDB 1.10.155
struct CachedErrorMessage
{
    void* vftable;
    const char* text;
};

// src: PDB 1.10.155
struct StackDataWriteFunctor
{
    void* vftable;
    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
};

// Captured state of the keyword-removal lambda.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    const void* pKeyword;
    void* pSelf;
    unsigned char reserved[8];
};

// Tail of the scrap-function implementation vtable.
struct FuncImplVtable
{
    void* reserved[4];
    void (__fastcall* destroy)(void*, bool);
};

// Zeroed state published before the memory-manager init check.
struct Guard
{
    volatile int state;
};

struct Locals
{
    union
    {
        struct
        {
            void* vftable;
            unsigned short uniqueID;
        } compare;
        CachedErrorMessage error;
    };
    BSFixedString errorString;
    StackDataWriteFunctor writeFunctor;
    unsigned char localStorage[24];
    void* funcImpl;
};

// GameScript::`anonymous namespace'::mem_ObjectReference_RemoveKeyword
// src: PC_PDB_2019 0x14140d630
extern "C" void FUN_14140d630(
    void* apVM,
    unsigned int auiStackID,
    RefrOrInventoryObj* apSelf,
    const void* arg1)
{
    Locals locals;
    Guard guard;
    guard.state = 0;

    if (arg1 != nullptr)
    {
        if (apSelf->pRef != nullptr)
        {
            FUN_1400899e0(apSelf->pRef->pExtraDataList, arg1, false);
            if (apSelf->pRef != nullptr)
                FUN_1403f71a0(apSelf->pRef);
        }
        else
        {
            void* pContainer = apSelf->pContainer;
            locals.compare.vftable = (void*)DAT_142da6e10;
            unsigned short uniqueID = apSelf->usUniqueID;
            locals.writeFunctor.bShouldSplitStacks = true;
            locals.writeFunctor.bTransferEquippedToSplitStack = false;
            locals.compare.uniqueID = uniqueID;
            locals.writeFunctor.vftable = (void*)DAT_142da6e28;

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            void* heap = FUN_141b0e470(DAT_1438cc980);
            FuncImpl* impl = (FuncImpl*)FUN_141b13f70(heap, sizeof(FuncImpl), __alignof(FuncImpl));
            if (impl != nullptr)
            {
                const void** vt = &impl->vftable;
                *vt = DAT_142db0ee8;
                impl->pKeyword = arg1;
                impl->pSelf = apSelf;
            }
            locals.funcImpl = impl;
            locals.writeFunctor.bShouldSplitStacks = true;
            locals.writeFunctor.bTransferEquippedToSplitStack = false;

            FUN_1403fb460(pContainer, &locals.compare, &locals.writeFunctor, false);

            if (locals.funcImpl != nullptr)
            {
                FuncImplVtable* vt = *(FuncImplVtable**)locals.funcImpl;
                vt->destroy(locals.funcImpl, locals.funcImpl != locals.localStorage);
            }
        }
    }
    else
    {
        FUN_14270a120(&locals.error);
        locals.error.vftable = (void*)DAT_142d8dce0;
        locals.error.text = DAT_142da9190;
        FUN_141b41ca0(&locals.errorString);
        void** vmVtable = *(void***)apVM;
        ((void(__fastcall*)(void*, const void*, unsigned int, unsigned int))vmVtable[60])(
            apVM, &locals.error, auiStackID, 2);
        FUN_141b41e60(&locals.errorString);
        FUN_14270a140(&locals.error);
    }
}
}   // namespace f4m_14140d630

// @f4 0x14140d7f0
namespace f4m_14140d7f0 {
extern "C" void FUN_1400899e0(void* self, void* param, uint32_t flags);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_14140d7f0_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_14140d7f0(FUN_14140d7f0_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 0);
    void* ptr = *self->unk08;
    if (ptr != nullptr) {
        FUN_1403f71a0(ptr);
    }
}
}   // namespace f4m_14140d7f0

// @f4 0x14140d830
namespace f4m_14140d830 {
extern void* DAT_145aa4288;
extern void* DAT_1458cee90;

bool FUN_1400f73a0(void* manager, void* target, uint32_t flags);
bool FUN_1400e4680(void* global, void* object);
uint32_t FUN_1400f8b00(void* manager, void* target, uint32_t flags);
void FUN_1400e3d80(void* global, void* object, uint32_t value, uint32_t extra);

struct Object_14140d830
{
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8(uint32_t code) = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440(uint32_t mode, uint8_t flag) = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void* unk460() = 0;

    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t kind;
    uint8_t unk1b[0x9d];
    void* target;
};

void FUN_14140d830(Object_14140d830* object)
{
    Object_14140d830* match = (object->kind == 0x41) ? object : nullptr;
    if (match)
        return object->unk3b8(0x37);

    object->unk440(0, 1);

    void* initialTarget = object->target;
    object->flags |= 0x08000000u;
    if (!initialTarget)
        return;

    if (!FUN_1400f73a0(DAT_145aa4288, initialTarget, 0))
        return;

    if (object->unk460())
        return;

    if (FUN_1400e4680(DAT_1458cee90, object))
        return;

    void* manager = DAT_1458cee90;
    uint32_t value = FUN_1400f8b00(DAT_145aa4288, object->target, 0);
    FUN_1400e3d80(manager, object, value, 0);
}
}   // namespace f4m_14140d830

// @f4 0x14140d900
namespace f4m_14140d900 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub100_14140d900 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x18];
    BSReadWriteLock lock;
};

struct Obj_14140d900 {
    uint8_t unk00[0x100];
    Sub100_14140d900* sub100;
};

struct Arg3_14140d900 {
    Obj_14140d900* obj;
    uint64_t a;
    uint16_t b;
};

extern "C" bool FUN_1400804c0(void* target, uint8_t val);
extern "C" void FUN_14140d830(Obj_14140d900* obj);
extern "C" void FUN_141403a70(uint64_t a, uint16_t b, uint32_t c, uint8_t d, uint8_t e);

void Fn_14140d900(void*, void*, Arg3_14140d900* arg3) {
    Obj_14140d900* obj = arg3->obj;
    if (obj) {
        Sub100_14140d900* s = obj->sub100;
        bool res;
        {
            AutoWriteLock guard(&s->lock);
            res = FUN_1400804c0(s->unk08, 0x35);
        }
        if (res) {
            FUN_14140d830(obj);
        }
    } else {
        FUN_141403a70(arg3->a, arg3->b, 0, 0xff, 0);
    }
}
}   // namespace f4m_14140d900

// @f4 0x14140d990
namespace f4m_14140d990 {
void FUN_1414038b0(void*, void*, void*, void*, uint64_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14140d990(void* p0, void* p1, void* p2, void* p3)
{
    FUN_1414038b0(p0, p1, p2, p3, 0x0, 0x0);
}
}   // namespace f4m_14140d990

// @f4 0x14140db60
namespace f4m_14140db60 {
void FUN_1414038b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_14140db60(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1414038b0(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 0);
}
}   // namespace f4m_14140db60

// @f4 0x14140db90
namespace f4m_14140db90 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145ac64f0;
void FUN_140d5f230(void*, void*, void*);

void FUN_14140db90(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d5f230(DAT_145ac64f0, apArg3, apArg3);
}
}   // namespace f4m_14140db90

// @f4 0x14140dea0
namespace f4m_14140dea0 {
void FUN_140089b00(char*, char*);
void FUN_1403f71a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14140dea0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    FUN_140089b00(arg1, value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value4 = *reinterpret_cast<char**>(value3);
    if (value4 != 0) {
        FUN_1403f71a0(value4);
    }
}
}   // namespace f4m_14140dea0
