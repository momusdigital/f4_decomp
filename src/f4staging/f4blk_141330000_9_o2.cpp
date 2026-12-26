// src/f4staging/f4blk_141330000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413390b0
namespace f4m_1413390b0 {
// The hash of a key.  src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The key holder.  src: reasoned name
struct Obj
{
    void* m_p0;   // 0x00
};

// The map.  src: reasoned name
struct Map
{
    char pad000[0x10];
    char m_x10[0x20];
    void* m_p30;   // 0x30
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// The argument.  src: reasoned name
struct Some
{
    Map* m_p0;   // 0x00
};

// Computes the hash of the key.  src: reasoned name
extern "C" void FUN_141b10830(Hash* aOut, void* aKey, unsigned int aSeed);

// Removes the entry for the key.  src: reasoned name
extern "C" void FUN_1412f4d80(void* aMap, void* aEntry, unsigned int aHash, void* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
void FUN_1413390b0(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    Map* m = a2->m_p0;

    Hash h;
    FUN_141b10830(&h, p->m_p0, 0);

    Iter it;
    FUN_1412f4d80((char*)m + 0x10, m->m_p30, h.value, p, &it);
}
}   // namespace f4m_1413390b0

// @f4 0x141339110
namespace f4m_141339110 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_141339110(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sMenu Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141339110

// @f4 0x1413391a0
namespace f4m_1413391a0 {
const char* FUN_141b41fe0(const void* name) throw();
void FUN_141337ec0(void* target, const char* a, const char* b, const char* c, void* d, void* e, void* f);

struct Named_1413391a0
{
    char pad[0x40];
    const char* name;
};

struct Owner_1413391a0
{
    void* f0;
    void* f8;
    void* f10;
    Named_1413391a0* source;
};

int FUN_1413391a0(Owner_1413391a0* self, void* name, void** target)
{
    if (*target)
    {
        const char* c = FUN_141b41fe0(name);
        const char* n = self->source->name;
        FUN_141337ec0(*target, n ? n : "", "menu open/close events for", c, self->f0, self->f8, self->f10);
    }
    return 1;
}
}   // namespace f4m_1413391a0

// @f4 0x141339250
namespace f4m_141339250 {
struct RefHolder
{
    void* handle;
    void* name;
    void* logger;
    void* source;
};

struct RefOwner
{
    void* object;
};

struct ErrorContext
{
    void* source;
    void* owner;
};

struct CachedError
{
    void* vt;
    void* context;
};

struct ErrorFrame
{
    ErrorContext context;
    CachedError error;
    BSFixedString text;
};

extern unsigned char DAT_142d90b88[];

void* FUN_1426ec110(void*);
int FUN_141b42170(void*);
bool FUN_142710cc0(void*, void*);
void FUN_14270a120(void*) throw();
void FUN_141b41ca0(void*);
void FUN_14270a8f0(void*, void*, unsigned int);
void FUN_141b41e60(void*);
void FUN_14270a140(void*);

int FUN_141339250(RefHolder* apArg1, RefOwner* apArg2)
{
    if (apArg2->object != 0 && FUN_1426ec110(apArg2->object) == apArg1->handle)
    {
        if (FUN_141b42170(apArg1->name) == 0 || FUN_142710cc0(apArg1->name, apArg2->object))
        {
            ErrorFrame frame;
            frame.context.source = apArg1->source;
            void* logger = apArg1->logger;
            frame.context.owner = apArg2;
            FUN_14270a120(&frame.error);
            frame.error.vt = DAT_142d90b88;
            frame.error.context = &frame.context;
            FUN_141b41ca0(&frame.text);
            FUN_14270a8f0(logger, &frame.error, 0);
            FUN_141b41e60(&frame.text);
            FUN_14270a140(&frame.error);
        }
    }
    return 1;
}
}   // namespace f4m_141339250

// @f4 0x141339340
namespace f4m_141339340 {
char* FUN_141b41fe0(char*);
void FUN_141337ec0(char*, char*, const char*, char*, char*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141339340(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* result2 = FUN_141b41fe0(arg1);
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value5 = *reinterpret_cast<char**>((value4 + 0x40));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value7 = *reinterpret_cast<char**>(arg0);
        char* value8 = *reinterpret_cast<char**>(arg2);
        char* value9 = value5 != 0 ? value5 : DAT_142c4bb83;
        FUN_141337ec0(value8, value9, "tutorial event", result2, value7, value6, value3);
    }
    return 1;
}
}   // namespace f4m_141339340

// @f4 0x1413393e0
namespace f4m_1413393e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* value);
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};

class FixedLengthMemoryManagementPol
{
};

template <class CharT, uint32_t Size, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
    const char* Get() const { return pData ? pData : ""; }

    CharT staticBuffer[Size];
    CharT* pData;
    uint32_t lengthInfo;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* buffer, uint32_t length, bool flag) const;
    };
}

struct ScriptObjectRef
{
    BSScript::Object* object;
};

struct MenuEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString prefix;
};

struct MenuEventLogFunctor
{
    MenuEventHandler* handler;
    ScriptObjectRef* objectRef;

    void FUN_1413393e0(BSFixedString& arMessage) const;
};

void MenuEventLogFunctor::FUN_1413393e0(BSFixedString& arMessage) const
{
    char objectName[1024];
    objectRef->object->CastToString(objectName, sizeof(objectName), false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.pData = 0;
    buffer.lengthInfo = 0;
    buffer.SPrintF("%s%s is registered for looks menu events", handler->prefix.c_str(), objectName);

    arMessage = buffer.Get();
}
}   // namespace f4m_1413393e0

// @f4 0x1413394a0
namespace f4m_1413394a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413394a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413394a0

// @f4 0x141339520
namespace f4m_141339520 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141339520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141339520

// @f4 0x141339590
namespace f4m_141339590 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_141339a90(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x6c: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141339590(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x6c, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x6c, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_141339a90(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141339590

// @f4 0x1413397e0
namespace f4m_1413397e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413397e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413397e0

// @f4 0x141339830
namespace f4m_141339830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141339830(ManagedObject* const& object)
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
}   // namespace f4m_141339830

// @f4 0x1413398b0
namespace f4m_1413398b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1413398b0(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1413398b0

// @f4 0x1413398d0
namespace f4m_1413398d0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1413398d0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1413398d0

// @f4 0x141339930
namespace f4m_141339930 {
namespace BSStorageDefs {
enum ErrorCode { E_NO_ERROR = 0 };
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSStorage {
public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abTerminate);
};

struct SaveStorageWrapper {
    BSStorage* mpStorage;
    BSStorageDefs::ErrorCode WriteString(const BSFixedString& aKey, bool abTerminate) const {
        return mpStorage->WriteString(aKey.QString(), abTerminate);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
bool SaveEmptySet(BSStorage& arStorage);

namespace Internal {
class EventRegistrationObjectList {
public:
    bool Save(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
              const BSScript::IHandleReaderWriter& arHandleReaderWriter,
              BSStorage& arStorage) const;
};
}
}

struct Lambda_fb16b42b9f66e88dc3caf2fc1338de59 {
    bool* pbSuccess;
    SaveStorageWrapper* pWrapper;
    const BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    const BSScript::IHandleReaderWriter* pHandleReaderWriter;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue) const;
};

// src: PC_PDB_2019 0x141339930
BSContainer::ForEachResult Lambda_fb16b42b9f66e88dc3caf2fc1338de59::operator()(
    const BSFixedString& aKey,
    GameScript::Internal::EventRegistrationObjectList* const& apValue) const
{
    *pbSuccess = *pbSuccess && (pWrapper->WriteString(aKey, true) == BSStorageDefs::E_NO_ERROR);
    if (apValue) {
        *pbSuccess = *pbSuccess && apValue->Save(*pSaveLoadInterface, *pHandleReaderWriter, *pStorage);
    } else {
        *pbSuccess = *pbSuccess && GameScript::SaveEmptySet(*pStorage);
    }
    return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141339930

// @f4 0x141339a10
namespace f4m_141339a10 {
// src: PC_PDB_2019 0x141339a10

struct ScatterTable {
    uint32_t pad00;
    uint32_t freeCount;
    uint32_t capacity;
    bool empty() const { return (freeCount - capacity) == 0; }
};

struct List {
    char pad_00[0x10];
    ScatterTable table;
    char pad_1C[0x14];
    void* entries;
};

struct MatchFunctor {};
void FUN_141b10830(unsigned int* crc, unsigned __int64 key, unsigned int seed);
bool FUN_1412f4d80(void* table, void* entries, unsigned int crc, void* key, void* functor);

uint32_t FUN_141339a10(void* a_this, void* a_formal, List*& apList, bool& arbRemove)
{
    arbRemove = true;
    List* list = apList;
    if (list)
    {
        uint32_t crc;
        void* key = *(void**)a_this;
        FUN_141b10830(&crc, *(unsigned __int64*)key, 0);

        MatchFunctor functor;
        FUN_1412f4d80(&list->table, list->entries, crc, key, &functor);

        arbRemove = apList->table.empty();
    }
    return 1;
}
}   // namespace f4m_141339a10

// @f4 0x141339a90
namespace f4m_141339a90 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141339a90_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141339a90_Holder {
    void* f00;
    _141339a90_Ref* ref;
};

struct _141339a90_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141339a90_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141339a90_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141339a90_Self {
    _141339a90_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt);
};

void __fastcall _141339a90_Self::ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt) {
    _141339a90_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x6c, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141339a90
