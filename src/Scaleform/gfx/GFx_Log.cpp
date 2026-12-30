// Functions of Scaleform/gfx/GFx_Log in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include "shared/ObjectSlot.h"

// @f4 0x142129a50  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_float {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x1a8];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class DoubleFormatter : public Formatter {
public:
    DoubleFormatter(MsgFormat& f, double v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const float& v);
};

void MsgFormat::FormatD1(const float& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) DoubleFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_float

// @f4 0x142129b60  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Log_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142129bb0  Scaleform/gfx/GFx_Log.h:229
namespace ns_Scaleform_GFx_LogState_ctor {
// src: PC_PDB_2019 0x142129bb0

extern "C" char Scaleform_RefCountImplCore_vftable[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char Scaleform_GFx_LogState_vftable_State[];
extern "C" char Scaleform_GFx_LogState_vftable_LogBase[];
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);

namespace Scaleform {
class Log;
namespace GFx {

class LogState {
public:
    void* vptr_State;         // 0x00
    volatile int RefCount;    // 0x08
    int pad0C;                // 0x0c
    int SType;                // 0x10
    int pad14;                // 0x14
    void* vptr_LogBase;       // 0x18
    Log* pLog;                // 0x20

    LogState(Log* log);
};

LogState::LogState(Log* log)
{
    vptr_State = Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    vptr_State = Scaleform_GFx_LogState_vftable_State;
    SType = 2;
    vptr_LogBase = Scaleform_GFx_LogState_vftable_LogBase;
    if (log)
        Scaleform_RefCountImpl_AddRef(log);
    pLog = log;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LogState_ctor

// @f4 0x142129c30  Scaleform/gfx/GFx_Log.h:230
namespace ns_Scaleform_GFx_LogState_dtor {
struct LogState;

struct LogState
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* pLog; // +0x20
};

extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable[];
extern unsigned char Scaleform_GFx_LogState_vftable_State[];
extern unsigned char Scaleform_GFx_LogState_vftable_LogBase[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_LogState_dtor(LogState* apArg1)
{
    apArg1->m0 = Scaleform_GFx_LogState_vftable_State;
    apArg1->m18 = Scaleform_GFx_LogState_vftable_LogBase;
    if (apArg1->pLog != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pLog);
    }
    apArg1->m18 = Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable;
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_LogState_dtor

// @f4 0x142129c90
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_LogBase_Scaleform_GFx_LogState_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_scalar_deleting_dtor

// @f4 0x142129cc0
namespace ns_Scaleform_GFx_LogState_scalar_deleting_dtor {
struct LogState;
struct MemoryHeap;

struct LogState
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable[];
extern unsigned char Scaleform_GFx_LogState_vftable_State[];
extern unsigned char Scaleform_GFx_LogState_vftable_LogBase[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_LogState_scalar_deleting_dtor(LogState* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_LogState_vftable_State;
    apArg1->m18 = Scaleform_GFx_LogState_vftable_LogBase;
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    apArg1->m18 = Scaleform_GFx_LogBase_Scaleform_GFx_LogState_vftable;
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LogState_scalar_deleting_dtor

// @f4 0x142129f30  Scaleform/gfx/GFx_Log.cpp:80
namespace ns_Scaleform_GFx_Format_Cxform {
namespace Scaleform {

namespace MsgFormat
{
    class Sink
    {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };
}

template <class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
uint64_t Format(const MsgFormat::Sink& sink, const char* fmt, const A0& a0, const A1& a1, const A2& a2, const A3& a3,
                const A4& a4, const A5& a5, const A6& a6, const A7& a7);

namespace Render
{
    class Cxform
    {
    public:
        float M[2][4];
    };
}

namespace GFx {

extern const char str_0_4_4_1_4_4_2_4_4_3_4_4_4_4_4[];

// src: PC_PDB_2019 0x142129f30
char* Format(char* buf, uint64_t bufSize, const Render::Cxform& cxform)
{
    MsgFormat::Sink sink;
    sink.Kind = 2;
    sink.pBuffer = buf;
    sink.BufferSize = bufSize;
    Scaleform::Format(sink, str_0_4_4_1_4_4_2_4_4_3_4_4_4_4_4, cxform.M[0][0], cxform.M[1][0], cxform.M[0][1], cxform.M[1][1],
                      cxform.M[0][2], cxform.M[1][2], cxform.M[0][3], cxform.M[1][3]);
    return buf;
}

}
}
}   // namespace ns_Scaleform_GFx_Format_Cxform

// @f4 0x142129fc0  Scaleform/gfx/GFx_Log.cpp:62
namespace ns_Scaleform_GFx_StateBag_GetLog {
namespace Scaleform {
class RefCountVImpl;
}
uint8_t * Scaleform_GFx_StateBag_GetLog(uint8_t *self,uint8_t *a1);
namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

int64_t Scaleform_Log_GetGlobalLog();

uint8_t * Scaleform_GFx_StateBag_GetLog(uint8_t *self,uint8_t *a1)
{
    struct { int64_t v; } w_v1;
    int64_t v2;

    w_v1.v = (*(int64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,2);
    v2 = *(int64_t *)(w_v1.v + 0x20);
    if (v2 == 0) {
        v2 = Scaleform_Log_GetGlobalLog();
        if (v2 == 0) goto LAB;
    }
    ((Scaleform::RefCountVImpl *)(v2))->AddRef();
LAB:
    *(int64_t *)a1 = v2;
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return a1;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetLog

// @f4 0x14212a020  Scaleform/gfx/GFx_Log.cpp:52
namespace ns_Scaleform_GFx_StateBag_GetLogState {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetLogState(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetLogState

// @f4 0x14212a040  Scaleform/gfx/GFx_Log.h:183
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_Scaleform_GFx_LogState_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x14212a050  Scaleform/gfx/GFx_Log.cpp:40
namespace ns_Scaleform_GFx_LogState_LogMessageByType {
// src: PC_PDB_2019 0x14212a050

namespace Scaleform {

class LogMessageId {
public:
    LogMessageId(int id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    int Id;
};

namespace GFx {

class LogState {
public:
    void LogMessageByType(LogMessageId messageType, const char* pfmt, ...);

private:
    virtual void v00();
    virtual void v01(LogMessageId& messageType, const char* pfmt, va_list args);

    void* reserved[4];
};

void LogState::LogMessageByType(LogMessageId messageType, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);

    LogMessageId copy = messageType;
    v01(copy, pfmt, args);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LogState_LogMessageByType

// @f4 0x14212a080  Scaleform/gfx/GFx_Log.cpp:31
namespace ns_Scaleform_GFx_LogState_LogMessageVarg {
struct Log
{
    virtual void unk00();
    virtual void LogMessageVarg(uint32_t* value, void* arg3, void* arg4);
};

struct LogState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Log* pLog;
};

extern "C" Log* Scaleform_Log_GetGlobalLog(Log* current);

void Scaleform_GFx_LogState_LogMessageVarg(LogState* source, const uint32_t& messageType, void* fmt, void* argList)
{
    Log* target = source->pLog;
    if (target == 0)
    {
        Log* result = Scaleform_Log_GetGlobalLog(target);
        target = result;
        if (result == 0)
            return;
    }

    uint32_t localValue = messageType;
    target->LogMessageVarg(&localValue, fmt, argList);
}
}   // namespace ns_Scaleform_GFx_LogState_LogMessageVarg

// @f4 0x14212a0e0  Scaleform/gfx/GFx_Log.cpp:57
namespace ns_Scaleform_GFx_StateBag_SetLog {
// src: PC_PDB_2019 0x14212a0e0
// Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
// Scaleform/GFx/GFx_Log.cpp

namespace Scaleform {
class Log;
namespace GFx {
class LogState;
class StateBag
{
public:
    void SetLog(Log* log);
};
} // namespace GFx
} // namespace Scaleform

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" Scaleform::GFx::LogState* Scaleform_GFx_LogState_ctor(Scaleform::GFx::LogState* self, Scaleform::Log* log);

void Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
{
    void* memory = ((void* (__fastcall*)(void*, unsigned __int64, unsigned))(*(void***)Scaleform_Memory_pGlobalHeap)[10])(Scaleform_Memory_pGlobalHeap, 0x28, 0);
    LogState* state;
    if (memory)
        state = Scaleform_GFx_LogState_ctor((LogState*)memory, log);
    else
        state = 0;
    ((void (__fastcall*)(void*, int, LogState*))(*(void***)this)[2])(this, 2, state);
    if (state)
        Scaleform_RefCountImpl_Release(state);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetLog
