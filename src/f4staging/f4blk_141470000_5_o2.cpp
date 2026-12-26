// src/f4staging/f4blk_141470000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <cstring>

// @f4 0x1414751b0
namespace f4m_1414751b0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_1426ef070(void* var, const void* str);
uint32_t __fastcall FUN_1404de1a0(const void* var);
}

struct MemCtx_1414751b0 {
    uint32_t saved;
    MemCtx_1414751b0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_1414751b0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_1414751b0 {
    uint64_t raw;
    TypeInfo_1414751b0() {}
    TypeInfo_1414751b0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1414751b0 {
    TypeInfo_1414751b0 type;
    uint64_t value;
    Variable_1414751b0() {}
    Variable_1414751b0(TypeInfo_1414751b0 ty) : type(ty), value(0) {}
    ~Variable_1414751b0() { FUN_1426f0960(this); }
    void Swap(Variable_1414751b0& other) {
        TypeInfo_1414751b0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1414751b0 {
    uint64_t pad;
    Variable_1414751b0* data;
};

struct Src_1414751b0 {
    const void* f0;
    uint32_t f1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1414751b0
bool PackStruct_1414751b0(const Src_1414751b0& src, VarArray_1414751b0& outArr) {
    MemCtx_1414751b0 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_1414751b0 tmp(TypeInfo_1414751b0(2));
        FUN_1426ef070(&tmp, src.f0);
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.f1;
        Variable_1414751b0 tmp(TypeInfo_1414751b0(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1414751b0

// @f4 0x141475400
namespace f4m_141475400 {
// src: reasoned layout: the container passed on sits at +8
struct Owner_141475400 {
    void* unk00;   // 00
    char list[8];  // 08
};

void* FUN_141476a40(void* list, void** item, bool flag);

// src: reasoned; passes the address of its second argument to FUN_141476a40 for the list at +8. Name unknown.
void* FUN_141475400(Owner_141475400* owner, void* item)
{
    void* local = item;
    return FUN_141476a40(owner->list, &local, true);
}
}   // namespace f4m_141475400

// @f4 0x141475430
namespace f4m_141475430 {
// src: reasoned; a three-field item passed by reference
struct Item_141475430 {
    void* first;   // 00
    int second;    // 08
    void* third;   // 10
    Item_141475430(void* first, int second, void* third) : first(first), second(second), third(third) {}
};

void* FUN_141476880(void* list, const Item_141475430& item, bool flag);

struct Owner_141475430 {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; adds an item built from the three values to the +8 list. Name unknown.
void* FUN_141475430(Owner_141475430* owner, void* first, int second, void* third)
{
    return FUN_141476880(owner->list, Item_141475430(first, second, third), true);
}
}   // namespace f4m_141475430

// @f4 0x141475460
namespace f4m_141475460 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    struct StreamBuffer
    {
        char pad00[0x10];
        char* pCurrent;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apBuffer);

    template <class T>
    BSStorageDefs::ErrorCode WriteData(T aData)
    {
        BSStorageDefs::ErrorCode e;
        if (UseStreamBuffer && upStreamBuffer)
        {
            e = PrepareStreamBuffer(sizeof(T));
            if (e == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            e = Write(sizeof(T), &aData);
        }
        return e;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

namespace BSScript
{
    class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
    struct IHandleReaderWriter { virtual ~IHandleReaderWriter(); };
}

struct Entry_141475460
{
    void* pObject;
    int iValue;
};

namespace GameScript
{
namespace Internal
{
    struct SaveLambda_141475460
    {
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
        BSStorage& arStorage;
        bool& retVal;
        int FUN_141475ab0(const Entry_141475460& e) const;
    };

    class StatsEventList
    {
    public:
        bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const;

        unsigned int uiRefCount;
        struct Array
        {
            Entry_141475460* data;
            unsigned int capacity;
            unsigned int pad;
            unsigned int size;
            const Entry_141475460* begin() const { return !size ? 0 : data; }
            const Entry_141475460* end() const { return !size ? 0 : data + size; }
        } Objects;
    };

    // src: PC_PDB_2019 0x141475460
    bool StatsEventList::Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const
    {
        bool retVal = arStorage.WriteData(Objects.size) == BSStorageDefs::kSuccess;
        SaveLambda_141475460 f = { aSaveLoadInterface, arStorage, retVal };
        for (const Entry_141475460* it = Objects.begin(), *e = Objects.end(); it != e; ++it)
        {
            if (f.FUN_141475ab0(*it) != 1)
                break;
        }
        return retVal;
    }
}
}
}   // namespace f4m_141475460

// @f4 0x141475550
namespace f4m_141475550 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_141475550(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141475550

// @f4 0x141475890
namespace f4m_141475890 {
struct StatsEventList
{
    void* refCount;
    void* Objects;
    uint8_t pad10[0x8];
    int count;
};

struct Entry
{
    void* object;
    int value;
};

struct CachedErrorMessage
{
    void* vtable;
    void* capture;
    void* fixedString;
    void* linePrefix;
    void* event;
    Entry* entry;
    int value;
};

extern unsigned char DAT_142db5c90[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
int FUN_141b42170(void*);
void* FUN_1426ec110(void*);
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*);
void FUN_14270a8f0(void*, void*, unsigned int);
bool FUN_142710cc0(void*, void*);

void FUN_141475890(StatsEventList* apThis, void* apLinePrefix, void* apEvent, void* aObject, void* aScriptName, void* arLogger)
{
    CachedErrorMessage msg;
    void* value = 0;
    void* value2 = 0;
    int count = apThis->count;
    int index = 0;
    if (count != 0)
    {
        value2 = apThis->Objects;
        index = count;
        value = (uint8_t*)value2 + (((unsigned __int64)(uint32_t)index) << 4);
    }
    Entry* cur = (Entry*)value2;
    if ((void*)cur != (void*)value)
    {
        do
        {
            if ((&cur->object)[0] != 0 && (void*)FUN_1426ec110(cur->object) == (void*)aObject)
            {
                if (FUN_141b42170(aScriptName) == 0 || (FUN_142710cc0(aScriptName, cur->object)) != false)
                {
                    int value5 = cur->value;
                    msg.linePrefix = apLinePrefix;
                    msg.event = apEvent;
                    msg.entry = cur;
                    msg.value = value5;
                    FUN_14270a120(&msg);
                    msg.capture = &msg.linePrefix;
                    msg.vtable = DAT_142db5c90;
                    FUN_141b41ca0(&msg.fixedString);
                    FUN_14270a8f0(arLogger, &msg, 0);
                    FUN_141b41e60(&msg.fixedString);
                    FUN_14270a140(&msg);
                }
            }
            cur = (Entry*)((uint8_t*)cur + 16);
        } while (((void*)(cur)) != (void*)value);
    }
}
}   // namespace f4m_141475890

// @f4 0x141475a50
namespace f4m_141475a50 {
extern "C" void FUN_141475080(void* self, void* data, uint32_t count, void* items);

struct FUN_141475a50_Arg1 {
    void* data;
    uint32_t size;
    uint32_t pad0c;
    void* items;
};

struct FUN_141475a50_Arg2 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t size;
};

extern "C" int FUN_141475a50(FUN_141475a50_Arg1* self, FUN_141475a50_Arg2* other, uint8_t* out)
{
    int32_t a = static_cast<int32_t>(self->size);
    int32_t b = static_cast<int32_t>(other->size);
    uint8_t result = static_cast<uint8_t>(a >= b);
    *out = result;
    if (result != 0) {
        FUN_141475080(other, self->data, self->size, self->items);
    }
    return 1;
}
}   // namespace f4m_141475a50

// @f4 0x141475ab0
namespace f4m_141475ab0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStream
{
    void* unk00;
    void* unk08;
    char* pWritePos;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (bUseStream && pStream)
        {
            err = PrepareStreamBuffer(sizeof(T));
            if (err == BSStorageDefs::kNoError)
            {
                BSStorageStream* pS = pStream;
                *(T*)pS->pWritePos = aValue;
                pS->pWritePos += sizeof(T);
            }
        }
        else
        {
            err = Write(sizeof(T), (const char*)&aValue);
        }
        return err;
    }

    void* unk08;
    BSStorageStream* pStream;
    bool bUseStream;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

class TESForm;

namespace BSScript
{
    // Turns game objects into the handles the script save stores.
    class IHandleReaderWriter
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual void v10();
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual void v38();
        virtual uint64_t GetHandle(const TESForm* apForm) const;
    };
}

// One tracked stat: the form and its value.
struct TrackedStatEntry
{
    const TESForm* pForm;
    uint32_t uiValue;
};

// The per-entry save lambda: writes the form's handle, then the value.
struct SaveTrackedStatFunctor
{
    const BSScript::IHandleReaderWriter& aHandleReaderWriter;
    BSStorage& arStorage;
    bool& bResult;

    BSContainer::ForEachResult FUN_141475ab0(const TrackedStatEntry& aObj) const;
};

BSContainer::ForEachResult SaveTrackedStatFunctor::FUN_141475ab0(const TrackedStatEntry& aObj) const
{
    bResult = arStorage.WriteValue(aHandleReaderWriter.GetHandle(aObj.pForm)) == BSStorageDefs::kNoError;
    bResult = bResult && arStorage.WriteValue(aObj.uiValue) == BSStorageDefs::kNoError;
    return bResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141475ab0

// @f4 0x141475be0
namespace f4m_141475be0 {
extern "C" {
    extern const char DAT_142db5bd0[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141475be0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141475be0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141475be0(void*** a, void* dst) {
    _FmtBuf_141475be0 b;
    FUN_140550b00(&b, DAT_142db5bd0, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141475be0

// @f4 0x141475c70
namespace f4m_141475c70 {
namespace BSScript {
class Object;
}
void FUN_141475c70(uint64_t *a1,uint8_t *a2);
namespace BSScript {
class Object {
public:
    void CastToString(char *, unsigned int, bool) const;
};
}

int FUN_140550b00(uint8_t *, char *, uint64_t, char *, uint64_t, uint32_t, ...);
uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_141475c70(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s818;
    char s408 [1024];

    ((BSScript::Object *)(*(uint8_t **)a1[2]))->CastToString(s408, 0x400, false);
    m_s818.f1 = (char *)0x0;
    m_s818.f2 = 0;
    FUN_140550b00(m_s818.f0,"%s%s registered for tracked stat \"%s\" at threshold %d",*a1,s408, a1[1],*(uint32_t *)(a1 + 3));
    v1 = "";
    if (m_s818.f1 != (char *)0x0) {
        v1 = m_s818.f1;
    }
    FUN_141b41e70(a2,v1);
    return;
}
}   // namespace f4m_141475c70

// @f4 0x141475d20
namespace f4m_141475d20 {
const char* FUN_141b41fe0(void*);

int FUN_141475d20(void*, void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_141475d20

// @f4 0x141475d60
namespace f4m_141475d60 {
const char* FUN_141b41fe0(void*);

int FUN_141475d60(void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_141475d60

// @f4 0x141475dc0
namespace f4m_141475dc0 {
namespace BSStorageDefs {
    enum ErrorCode {
        kError_None = 0
    };
}

struct BSStorageStreamBuffer {
    char* m_start;
    size_t m_size;
    char* m_current;

    template <class T>
    void WriteValue(T aValue) {
        *reinterpret_cast<T*>(m_current) = aValue;
        m_current += sizeof(T);
    }
};

class BSStorage {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode WriteRaw(size_t aLength, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

    friend struct TrackedStatWriter;

public:
    uint64_t m_field08;
    BSStorageStreamBuffer* m_buffer;
    bool m_useBuffer;
};

struct TrackedStatWriter {
    BSStorage* m_storage;

    bool FUN_141475dc0(const BSFixedString& aString) const;
};

bool TrackedStatWriter::FUN_141475dc0(const BSFixedString& aString) const {
    const char* str = aString.QString();
    BSStorage* storage = m_storage;
    uint32_t length = str ? static_cast<uint32_t>(strlen(str)) : 0;
    BSStorageDefs::ErrorCode err;
    if (storage->m_useBuffer && storage->m_buffer) {
        err = storage->PrepareStreamBuffer(static_cast<size_t>(length) + sizeof(uint32_t));
        if (err == BSStorageDefs::kError_None) {
            BSStorageStreamBuffer* buf = storage->m_buffer;
            uint32_t strLen = str ? static_cast<uint32_t>(strlen(str)) : 0;
            buf->WriteValue<uint32_t>(strLen);
            if (strLen != 0) {
                memcpy_s(buf->m_current, buf->m_size - (buf->m_current - buf->m_start), str, strLen);
                buf->m_current += strLen;
            }
        }
    } else {
        err = storage->Write<uint32_t>(length);
        if (err == BSStorageDefs::kError_None && length != 0) {
            err = storage->WriteRaw(length, str);
        }
    }
    return err == BSStorageDefs::kError_None;
}
}   // namespace f4m_141475dc0

// @f4 0x141475ef0
namespace f4m_141475ef0 {
// src: reasoned layout: a pointer held at +0
struct Holder_141475ef0 {
    void* object;  // 00
};

int FUN_140466660(void* object, void* value, void* extra);

// src: reasoned; sets *done, then true when FUN_140466660 returns 0. Name unknown.
bool FUN_141475ef0(Holder_141475ef0* holder, void* value, bool* done)
{
    *done = true;
    return FUN_140466660(holder->object, value, 0) == 0;
}
}   // namespace f4m_141475ef0

// @f4 0x141475f70
namespace f4m_141475f70 {
void* FUN_141476a40(void* list, void** item, bool flag);

struct Target_141475f70 {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; passes a copy of the first argument value to FUN_141476a40 for the target +8 list. Name unknown.
void* FUN_141475f70(void* const* item, Target_141475f70* const* target)
{
    void* local = *item;
    return FUN_141476a40((*target)->list, &local, true);
}
}   // namespace f4m_141475f70

// @f4 0x141475fb0
namespace f4m_141475fb0 {
extern "C" void FUN_141476a40(void* self, void* out, uint8_t flag);

extern "C" int FUN_141475fb0(void* a1, void* a2, void** a3, uint8_t* a4)
{
    uint8_t flag = (*a3 == nullptr);
    *a4 = flag;
    if (!flag) {
        void* v = *reinterpret_cast<void**>(a1);
        uint8_t* p = static_cast<uint8_t*>(*a3) + 8;
        void* local = v;
        FUN_141476a40(p, &local, 1);
        *a4 = (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*a3) + 0x18) == 0);
    }
    return 1;
}
}   // namespace f4m_141475fb0
