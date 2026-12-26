// src/f4staging/f4blk_140d50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x140d55030
namespace f4m_140d55030 {
void FUN_140d54e30(void* owner, void* value);

void FUN_140d55030(void* owner)
{
    void* saved = owner;
    FUN_140d54e30((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_140d55030

// @f4 0x140d55050
namespace f4m_140d55050 {
extern "C" void FUN_140d54e30(void* target, void** pptr);

struct _140d55050_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _140d55050_Obj {
    uint8_t pad00[0x100];
    _140d55050_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140d55050(_140d55050_Obj* self, bool all) {
    if (all) {
        _140d55050_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            FUN_140d54e30(&p->target, &ptr);
        }
    } else {
        _140d55050_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_140d54e30(&p->target, &ptr);
    }
}
}   // namespace f4m_140d55050

// @f4 0x140d550d0
namespace f4m_140d550d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node_140d550d0
{
    char pad00[0x18];
    Node_140d550d0* next;       // 0x18
};

struct Queue_140d550d0
{
    bool FUN_140d550d0(Node_140d550d0** out);

    volatile long lock;         // 0x00
    char pad04[4];
    Node_140d550d0* head;       // 0x08
    Node_140d550d0** tail;      // 0x10
};

bool Queue_140d550d0::FUN_140d550d0(Node_140d550d0** out)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    Node_140d550d0* node = head;
    if (node)
    {
        *out = node;
        head = node->next;
        node->next = 0;
        result = true;
        if (!head)
            tail = &head;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lock, 0);
    return result;
}
}   // namespace f4m_140d550d0

// @f4 0x140d551c0
namespace f4m_140d551c0 {
void FUN_141b46f50(char*, char*, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);
extern char DAT_142d3d9f0[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d551c0(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3d9f0;
    uint32_t value1 = 2 - 1;
    FUN_141b46f50((arg0 + 0x8), arg1, value1, 2, 0x0, 0x0, 0x0);
    return arg0;
}
}   // namespace f4m_140d551c0

// @f4 0x140d55210
namespace f4m_140d55210 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d3d9f0[];
void FUN_141b46fa0(void* apThis);
void FUN_141b0f500(Object* apThis);

void FUN_140d55210(Object* apThis)
{
	apThis->pVtable = DAT_142d3d9f0;
	FUN_141b46fa0(&apThis->k8);
	FUN_141b0f500(apThis);
}
}   // namespace f4m_140d55210

// @f4 0x140d55240
namespace f4m_140d55240 {
uint32_t FUN_141b477e0(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d55240(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = FUN_141b477e0((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d55240

// @f4 0x140d55270
namespace f4m_140d55270 {
uint32_t FUN_141b47920(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d55270(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = FUN_141b47920((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d55270

// @f4 0x140d552a0
namespace f4m_140d552a0 {
uint32_t FUN_141b47b00(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d552a0(char* arg0)
{
    uint32_t out1;
    uint32_t result1 = FUN_141b47b00((arg0 + 0x8), &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace f4m_140d552a0

// @f4 0x140d552d0
namespace f4m_140d552d0 {
extern "C" int FUN_141b47a60(void* field, int64_t offset, uint32_t zero, void* out);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[8];
    uint32_t m_uFlags;  // 0x08
};

// src: reasoned name — seeks and keeps the high flag bit.
void FUN_140d552d0(Self* self, int32_t offset)
{
    int64_t newPosition;
    int result = FUN_141b47a60(&self->m_uFlags, offset, 0, &newPosition);
    self->m_uFlags = (self->m_uFlags & 0x80000000) | result;
}
}   // namespace f4m_140d552d0

// @f4 0x140d553e0
namespace f4m_140d553e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b0f500(void*, int);

void* FUN_140d553e0(void* apArg1, int apArg2)
{
    FUN_141b0f500(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d553e0

// @f4 0x140d55440
namespace f4m_140d55440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b0f520(void*, int);

void* FUN_140d55440(void* apArg1, int apArg2)
{
    FUN_141b0f520(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d55440

// @f4 0x140d554a0
namespace f4m_140d554a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d3d9f0[];
void FUN_141b46fa0(void* apThis);
void FUN_141b0f500(Object* apThis);

Object* FUN_140d554a0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d3d9f0;
	FUN_141b46fa0(&apThis->k8);
	FUN_141b0f500(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d554a0

// @f4 0x140d55510
namespace f4m_140d55510 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d3da20[];
void FUN_141b0f520(Object* apThis);

Object* FUN_140d55510(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d3da20;
	FUN_141b0f520(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d55510

// @f4 0x140d55570
namespace f4m_140d55570 {
// src: PC_PDB_2019 0x140d55570 = `anonymous namespace'::MemoryManagerFileFactory::CloseSingletonFile (facts: Mathisto). Kept as FUN_: the anonymous-namespace decorated name carries a per-file hash (?A0x89b154ec) that cannot be reproduced here.

struct Task {
    virtual void Execute(uint32_t flags);
};

struct TaskObject {
    uint8_t unk00[8];
    Task task;          // +0x08
    uint8_t unk10[0x10];
    long refCount;      // +0x20
};

bool FUN_140d55570(TaskObject* self, Task** out)
{
    bool closed = (*out == &self->task) && (_InterlockedCompareExchange(&self->refCount, 0, 1) == 1);
    if (closed) {
        _mm_mfence();
        (*out)->Execute(0);
        *out = 0;
    }
    return closed;
}
}   // namespace f4m_140d55570

// @f4 0x140d556a0
namespace f4m_140d556a0 {
struct FileHandle;
void FUN_141b46f50(FileHandle* handle, const char* path, uint32_t mode, uint32_t share, bool flag0, void* extra,
                   bool flag1) throw();

// The open file behind a memory manager file; set up by the engine's own code.
struct FileHandle {
    FileHandle(const char* path) throw() { FUN_141b46f50(this, path, 1, 2, false, 0, false); }

    uint64_t storage[2];
};

// A file the memory manager writes its reports to.  src: RTTI
class MemoryManagerFile {
public:
    MemoryManagerFile(const char* path) throw() : handle(path) {}

    virtual void Unk00() throw();

    FileHandle handle;
};

// A flag that one user at a time can claim.
struct ClaimFlag {
    bool TryClaim() throw()
    {
        bool claimed = _InterlockedCompareExchange(&state, 1, 0) == 0;
        if (claimed) {
            _mm_mfence();
        }
        return claimed;
    }

    long state;
};

// Hands out the one memory manager file it has room for.
struct MemoryManagerFileFactory {
    bool FUN_140d556a0(const char* path, MemoryManagerFile** file) throw();

    uint64_t unk00;
    uint64_t storage[3];
    ClaimFlag inUse;
};

// Opens the file in the factory's own storage when it is not in use yet; false when it is.
bool MemoryManagerFileFactory::FUN_140d556a0(const char* path, MemoryManagerFile** file) throw()
{
    bool claimed = inUse.TryClaim();
    if (claimed) {
        *file = new (storage) MemoryManagerFile(path);
    }
    return claimed;
}
}   // namespace f4m_140d556a0

// @f4 0x140d557a0
namespace f4m_140d557a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d557a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d557a0

// @f4 0x140d557f0
namespace f4m_140d557f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d557f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d557f0

// @f4 0x140d55840
namespace f4m_140d55840 {
// vftable of MiscStatManager::`anonymous namespace'::RevertStatVisitor.  src: RTTI
extern const void* const DAT_142d3db78[];

// src: RTTI - MiscStatManager::`anonymous namespace'::RevertStatVisitor (only a vftable).
struct RevertStatVisitor140d55840 {
    const void* const* vftable;
};
// Visit every misc stat.
void FUN_1401e1500(RevertStatVisitor140d55840* visitor);

// src: RTTI - revert every misc stat.
void FUN_140d55840()
{
    RevertStatVisitor140d55840 visitor;
    visitor.vftable = DAT_142d3db78;
    FUN_1401e1500(&visitor);
}
}   // namespace f4m_140d55840

// @f4 0x140d55870
namespace f4m_140d55870 {
struct Object;
struct Visitor;
struct Num;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct Visitor
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Num
{
    volatile unsigned int value; // +0x0
};

extern unsigned char DAT_142d3db68[];
void* FUN_1401e1500(void*);
unsigned int FUN_1401e1650(void*);
void* FUN_140d0a110(void*, int);

void FUN_140d55870(Object* apArg1)
{
    Visitor visit;
    Num uiNum;
    unsigned int result = FUN_1401e1650(apArg1);
    uiNum.value = result;
    int value2 = apArg1->m14 + 4;
    if ((unsigned int)value2 > apArg1->m10)
    {
        FUN_140d0a110(apArg1, value2);
    }
    auto t1 = apArg1->m14;
    (*(int*)((uint8_t*)apArg1->m8 + ((unsigned int)t1))) = result;
    apArg1->m14 = value2;
    visit.m8 = apArg1;
    visit.m0 = DAT_142d3db68;
    FUN_1401e1500(&visit);
}
}   // namespace f4m_140d55870

// @f4 0x140d559c0
namespace f4m_140d559c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d559c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d559c0

// @f4 0x140d55a40
namespace f4m_140d55a40 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d55a40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55a40

// @f4 0x140d55ad0
namespace f4m_140d55ad0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d55ad0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d55ad0

// @f4 0x140d55af0
namespace f4m_140d55af0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d55af0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d55af0

// @f4 0x140d55b40
namespace f4m_140d55b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d55b40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d55b40

// @f4 0x140d55b90
namespace f4m_140d55b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d55b90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d55b90

// @f4 0x140d55c20
namespace f4m_140d55c20 {
char* FUN_141b41fe0(char*);
void FUN_1401e14d0(uint32_t, char*, char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d55c20(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    char* result1 = FUN_141b41fe0(arg2);
    FUN_1401e14d0(arg3, arg1, result1, 0, 0x1);
    return 1;
}
}   // namespace f4m_140d55c20

// @f4 0x140d55c60
namespace f4m_140d55c60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveString(const char* apString, unsigned int auiMaxLength) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace MiscStatManager
{
    enum MISC_STAT_TYPE
    {
    };

    // src: PC_PDB_2019 (MiscStatManager::MiscStatVisitor)
    class MiscStatVisitor
    {
    public:
        virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType) = 0;
    };

    namespace
    {
        // Saves each stat: its name, its type and its value (the buffer at 0x8).
        class SaveStatVisitor : public MiscStatVisitor
        {
        public:
            virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType);

            BGSSaveGameBuffer* pBuffer;   // 0x08
        };

        // src: PC_PDB_2019 0x140d55c60
        BSContainer::ForEachResult SaveStatVisitor::Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType)
        {
            pBuffer->SaveString(arStatID.QString(), 0);
            pBuffer->SaveData(static_cast<unsigned char>(aeType));
            pBuffer->SaveData(iValue);
            return BSContainer::Continue;
        }
    }
}
}   // namespace f4m_140d55c60

// @f4 0x140d55d60
namespace f4m_140d55d60 {
uint64_t FUN_141cde2d0();
uint64_t FUN_1428201f0(uint64_t, float, uint8_t, uint32_t, uint8_t);

extern unsigned char DAT_142d3db88[];
extern float DAT_1438c7bd8;

uint64_t FUN_140d55d60(uint64_t arg1)
{
    FUN_141cde2d0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3db88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x168) = static_cast<uint16_t>(0);
    const float value5 = DAT_1438c7bd8;
    FUN_1428201f0(arg1, value5, 1, 0, static_cast<uint8_t>(0));
    return arg1;
}
}   // namespace f4m_140d55d60

// @f4 0x140d55e40
namespace f4m_140d55e40 {
// SceneGraph // src: RTTI (class, vtable slot 68); field names and offsets // src: PDB 1.10.155
struct SceneGraph {
    char pad[0x160];                // BSSceneGraph base (fallback near distance lives there)
    float fCustomNearDistance;      // src: PDB 1.10.155
    float fCustomFarDistance;       // src: PDB 1.10.155
    bool bCustomNearDistanceActive; // src: PDB 1.10.155
    bool bCustomFarDistanceActive;  // src: PDB 1.10.155
};

// BSSceneGraph::GetNearDistance // src: PDB 1.10.155
float FUN_141cde7f0(SceneGraph* graph);

// SceneGraph::GetNearDistance // src: RTTI (SceneGraph, vtable slot 68)
// Returns the custom near distance while it is active, otherwise the base graph's near distance.
float FUN_140d55e40(SceneGraph* graph)
{
    if (graph->bCustomNearDistanceActive)
        return graph->fCustomNearDistance;
    return FUN_141cde7f0(graph);
}
}   // namespace f4m_140d55e40

// @f4 0x140d55e60
namespace f4m_140d55e60 {
class TESObjectCELL
{
public:
    float GetDataClipDist();
};

class BGSTerrainManager
{
public:
    char cPad[0x10];
    void* pLoaded;
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

struct TESSkyState
{
    char cPad[0x36c];
    int iMode;
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
    char cPad[0x58];
    TESObjectCELL* pInteriorCell;
    char cPad60[0x38];
    TESSkyState* pSky;
};

extern TES* DAT_145aa4288;
// BSSceneGraph's fNoLODFarDistance INI settings (value members): Max, Min, Pct.
extern float DAT_14384e918;
extern float DAT_14384e900;
extern float DAT_14384e930;

class BSSceneGraph
{
public:
    virtual float GetFarDistance();
    char cPad[0x150];
    bool bMenuMode;
    char cPad159[7];
};

class SceneGraph : public BSSceneGraph
{
public:
    virtual float GetFarDistance();
    float fCustomNearDistance;
    float fCustomFarDistance;
    bool bCustomNearDistanceActive;
    bool bCustomFarDistanceActive;
};

// src: PC_PDB_2019 0x140d55e60
float SceneGraph::GetFarDistance()
{
    float fFar; // Q14: one return (if/else chain) keeps the original register choice
    if (bCustomFarDistanceActive)
        fFar = fCustomFarDistance;
    else if (bMenuMode)
        fFar = 20480.0f;
    else
    {
        bool bNoScale;
        if (DAT_145aa4288 && DAT_145aa4288->GetWorldSpace() && !DAT_145aa4288->GetWorldSpace()->GetTerrainManager(false)->pLoaded)
        {
            fFar = DAT_14384e918;
            bNoScale = false;
        }
        else
        {
            fFar = 353840.0f;
            bNoScale = true;
        }
        if (DAT_145aa4288 && DAT_145aa4288->pInteriorCell && DAT_145aa4288->pSky->iMode == 1)
        {
            const float fClip = DAT_145aa4288->pInteriorCell->GetDataClipDist();
            if (fClip > 0.0f && !(fClip >= fFar)) // Q14: negated test keeps the original compare order
                fFar = fClip;
        }
        if (!bNoScale)
            fFar = (fFar - DAT_14384e900) * DAT_14384e930 + DAT_14384e900;
    }
    return fFar;
}
}   // namespace f4m_140d55e60

// @f4 0x140d55f70
namespace f4m_140d55f70 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d55f70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55f70

// @f4 0x140d55ff0
namespace f4m_140d55ff0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d55ff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55ff0
