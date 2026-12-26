// src/f4staging/f4blk_140530000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14053a430
namespace f4m_14053a430 {
// FUN_14053a430: a one-time step (a closure over a done flag, an object and a named entry): the first time, it marks
// itself done, hands the object to FUN_140538f00 and writes a message to the log in DAT_1458e0ae0, the text in
// DAT_142ca22ac with the entry's name, or the text in DAT_142ca2290 when the name is empty. The closure, the entry, its
// name and the log are private stand-ins in own words; the message texts are placeholder globals.

struct EntryName
{
    uint32_t FUN_141b42170() const;      // the name's length
    const char* FUN_141b41fe0() const;   // the name's text

    uint8_t unknown000[0x8];
};

struct NamedEntry
{
    uint8_t unknown000[0x8];
    EntryName name;
};

struct MessageLog;
struct StepTarget;

extern MessageLog* DAT_1458e0ae0;   // the log
extern const char DAT_142ca2290[];  // the message for an unnamed entry
extern const char DAT_142ca22ac[];  // the message with the entry's name

void FUN_141262e90(MessageLog* log, const char* format, ...);
void FUN_140538f00(StepTarget* target);

struct OneTimeStep
{
    void FUN_14053a430();

    bool* done;
    StepTarget* target;
    NamedEntry** entry;
};

void OneTimeStep::FUN_14053a430()
{
    if (!*done)
    {
        *done = true;
        FUN_140538f00(target);
        if ((*entry)->name.FUN_141b42170() == 0)
            FUN_141262e90(DAT_1458e0ae0, DAT_142ca2290);
        else
            FUN_141262e90(DAT_1458e0ae0, DAT_142ca22ac, (*entry)->name.FUN_141b41fe0());
    }
}
}   // namespace f4m_14053a430

// @f4 0x14053a840
namespace f4m_14053a840 {
extern const void* DAT_142c9c188[];

struct PapyrusObject
{
    const void* dispatch;
    volatile long references;
};

struct ObjectReference
{
    PapyrusObject* object;

    void CopyFrom(const ObjectReference& source)
    {
        object = source.object;
        if (source.object)
            _InterlockedIncrement(&source.object->references);
    }
};

struct AliasCallback;
struct ConsoleCallback
{
    uintptr_t callableStorage[3];
    void* callable;
};

struct AliasPrinter
{
    const void* dispatch;
    ConsoleCallback callback;
    ObjectReference owner;
    const char* aliasName;
};

void FUN_14053b4b0(ConsoleCallback* callback, const AliasCallback* action);

AliasPrinter* FUN_14053a840(AliasPrinter* printer, const ObjectReference& owner,
                            const char* aliasName, const AliasCallback* action)
{
    printer->dispatch = DAT_142c9c188;
    FUN_14053b4b0(&printer->callback, action);
    printer->owner.CopyFrom(owner);
    printer->aliasName = aliasName;
    return printer;
}
}   // namespace f4m_14053a840

// @f4 0x14053ab90
namespace f4m_14053ab90 {
// A reference-counted object; the count lives at +8, after the vtable pointer.
class RefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // 0x08
};

// A reference-counted pointer to a RefObject.
struct RefPtr
{
    RefObject* m_pObject;
};

// The callable the Papyrus variable pass stores in its std::function.
struct SetPapyrusVarFunctor
{
    RefPtr m_object;         // 0x00
    BSFixedString m_name;    // 0x08
    void* m_extra;           // 0x10
};

extern "C" void* DAT_142ca23c8[];
extern "C" void FUN_141b41d70(BSFixedString* self, const BSFixedString* other);

// The std::function callable wrapper for the functor above.
struct SetPapyrusVarFuncImpl
{
    void* m_vtbl;                     // 0x00
    SetPapyrusVarFunctor m_callable;  // 0x08
};

// Wraps the functor in its callable implementation.
SetPapyrusVarFuncImpl* FUN_14053ab90(SetPapyrusVarFuncImpl* self,
                                     const SetPapyrusVarFunctor* functor)
{
    self->m_vtbl = DAT_142ca23c8;
    self->m_callable.m_object.m_pObject = functor->m_object.m_pObject;
    if (functor->m_object.m_pObject)
        _InterlockedIncrement(&functor->m_object.m_pObject->m_uiRefCount);
    FUN_141b41d70(&self->m_callable.m_name, &functor->m_name);
    self->m_callable.m_extra = functor->m_extra;
    return self;
}
}   // namespace f4m_14053ab90
