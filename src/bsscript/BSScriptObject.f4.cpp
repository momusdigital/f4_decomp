// Functions of bsscript/BSScriptObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x1426ec220  bsscript/BSScriptObject.cpp:84
namespace ns_BSScript_Object_SaveObject {
// Papyrus save game: writes one script object. Packs its flag bits into a
// byte, writes its type and flag word, its optional bound data, then every
// variable value, reporting a failed write to the error log.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot
{
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct CachedString_BSFixedString_ctor {
    CachedString_BSFixedString_ctor();
    BSFixedString str;
};

const char* BSFixedString_QString(const BSFixedString* s);

class ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ErrorMessageCore_BSScript_ICachedErrorMessage_ctor();
    virtual void Unk00();
};

class ErrorMessage_BSScript_ICachedErrorMessage_dtor : public ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ~ErrorMessage_BSScript_ICachedErrorMessage_dtor();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_BSScript_ICachedErrorMessage_dtor {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_BSFixedString_ctor cached;      // +0x10
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<char*> ErrorText;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cur;                           // +0x10
};

class BSStorage;
int BSStorage_PrepareStreamBuffer(BSStorage* stream, uint32_t size);
int BSStorage_Write_unsigned_int(BSStorage* stream, uint32_t value);

class BSStorage {
public:
    virtual void V00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteBytes(uint32_t size, const void* data);

    bool CanBuffer() const { return UseStreamBuffer && buffer; }
    template <class T>
    void Put(const T& value)
    {
        StreamBuffer* out = buffer;
        *(T*)out->cur = value;
        out->cur += sizeof(T);
    }
    template <class T>
    bool Write(const T& value)
    {
        if (CanBuffer()) {
            if (BSStorage_PrepareStreamBuffer(this, sizeof(T)) != 0)
                return false;
            Put(value);
            return true;
        }
        return WriteBytes(sizeof(T), &value) == 0;
    }
    uint64_t unk08;
    StreamBuffer* buffer;                     // +0x10
    bool UseStreamBuffer;                          // +0x18
};

class IVirtualMachine {
public:
    virtual void V00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
    virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void V16(); virtual void V17();
    virtual void CreateStruct(); virtual void V19(); virtual void V1a(); virtual void BindNativeMethod();
    virtual void V1c(); virtual void V1d(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void V25(); virtual void V26(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void V2d(); virtual void V2e(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent(); virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
    virtual void V3c();
    virtual void PostError(ErrorText& error, int severity);   // +0x1e8
};

class IObjectHandlePolicy {
public:
    virtual void V00(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle(); virtual void GetHandleForObject();
    virtual void HasParent(); virtual void GetParentHandle(); virtual void GetHandleScriptsMovedFrom(); virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle(); virtual void PersistHandle(); virtual void ReleaseHandle();
    virtual void GetTypeName(uint64_t handle, BSFixedString* out);   // +0x78
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual void* GetTypeTable();                                    // +0x98
};

struct ObjectTypeInfo {
    void* unk00;
    void* unk08;
    BSFixedString sName;                     // +0x10
};

struct ScriptVariable {
    void* unk00;
    void* unk08;
};

bool BSScript_Internal_WritableStringTable_WriteString(void* table, BSStorage* stream, void* typeRef);
uint32_t BSScript_ObjectTypeInfo_GetVariableCount(ObjectTypeInfo* type);
void BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* type, BSFixedString* name, uint32_t index);
bool BSScript_Variable_WriteVariable(ScriptVariable* variable, BSStorage* stream, IVMSaveLoadInterface* vm);

extern "C" const char str_Failed_to_write_basic_script_data_for_s[];
extern "C" const char str_Failed_to_write_variable_s_on_script_s_a[];
extern "C" const char str_unknown_variable[];

class ScriptObject {
public:
    bool BSScript_Object_SaveObject(BSStorage& stream, IVMSaveLoadInterface* vm, IVirtualMachine* log);
    uint8_t PackFlags(const void* bound) const
    {
        uint32_t bits = flags;
        uint8_t saveFlags = 0;
        if (bits & 1)
            saveFlags = 1;
        if (bits & 2)
            saveFlags |= 8;
        if (bits & 4)
            saveFlags |= 2;
        if (bound)
            saveFlags |= 4;
        if (boundFlag & 1)
            saveFlags |= 0x10;
        return saveFlags;
    }

    uint32_t flags;                         // +0x00
    uint32_t unk04;
    ObjectTypeInfo* type;                       // +0x08
    void* typeRef;                          // +0x10
    union {
        uint64_t boundBits;                 // +0x18: bound data pointer, low bit a flag
        uint8_t boundFlag;
    };
    uint64_t handle;                        // +0x20
    uint64_t unk28;
    ScriptVariable variables[1];            // +0x30
};

struct BoundObject {
    void* unk00;
    uint32_t id80;
};

bool ScriptObject::BSScript_Object_SaveObject(BSStorage& stream, IVMSaveLoadInterface* akSaveLoadInterface, IVirtualMachine* akVM)
{
    char serrorText[1024];
    uint32_t* bound = (uint32_t*)(boundBits & ~(uint64_t)1);
    bool ok = stream.Write(PackFlags(bound)) && BSScript_Internal_WritableStringTable_WriteString(akSaveLoadInterface->GetTypeTable(), &stream, &typeRef);
    ok = ok && stream.Write((uint32_t)(flags >> 3));
    if (bound)
        ok = ok && BSStorage_Write_unsigned_int(&stream, bound[0x80 / 4]) == 0;
    if (!ok) {
        ContextSlot context(0x12);
        {
            CachedString_BSFixedString_ctor typeName;
            BSScript_Object_pHandlePolicy->GetTypeName(handle, &typeName.str);
            FormatTextBuffer(serrorText, 0x400, str_Failed_to_write_basic_script_data_for_s, BSFixedString_QString(&type->sName), BSFixedString_QString(&typeName.str));
            ErrorText error(serrorText);
            akVM->PostError(error, 2);
        }
        context.Restore();
    }
    bool result;
    if (flags & 1) {
        uint32_t count = BSScript_ObjectTypeInfo_GetVariableCount(type);
        result = ok && BSStorage_Write_unsigned_int(&stream, count) == 0;
        for (uint32_t i = 0; result && i < count; ++i) {
            result = result && BSScript_Variable_WriteVariable(&variables[i], &stream, akSaveLoadInterface);
            if (!result) {
                CachedString_BSFixedString_ctor typeName;
                BSScript_Object_pHandlePolicy->GetTypeName(handle, &typeName.str);
                BSFixedString varName(str_unknown_variable);
                BSScript_ObjectTypeInfo_GetNameForVariable(type, &varName, i);
                FormatTextBuffer(serrorText, 0x400, str_Failed_to_write_variable_s_on_script_s_a, BSFixedString_QString(&varName), BSFixedString_QString(&type->sName), BSFixedString_QString(&typeName.str));
                ErrorText error(serrorText);
                akVM->PostError(error, 2);
            }
        }
    }
    else
        result = ok && stream.Write((uint32_t)0);
    return result;
}
}   // namespace ns_BSScript_Object_SaveObject

// @f4 0x1426ec6c0  bsscript/BSScriptObject.cpp:159
namespace ns_BSScript_Object_SaveEmptyObject {
// src: PC_PDB_2019 0x1426ec6c0

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kSuccess = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    struct StreamBuffer {
        char pad00[0x10];
        char* pPos;
    };

    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            StreamBuffer* pBuffer = upStreamBuffer;
            *reinterpret_cast<T*>(pBuffer->pPos) = aValue;
            pBuffer->pPos += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    char pad08[8];
    StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;           // +0x18
};

extern const char str_empty[];
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& aString) const;
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual const Internal::WritableStringTable* GetWritableStringTable() const;
};

// src: PC_PDB_2019 (class name)
class Object {
public:
    static bool SaveEmptyObject(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface);
};

// src: PC_PDB_2019 0x1426ec6c0
bool Object::SaveEmptyObject(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface)
{
    bool bResult = false;
    if (arkStorage.Write(false) == BSStorageDefs::kSuccess) {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        unsigned int uiZero = 0;
        if (akSaveLoadInterface.GetWritableStringTable()->WriteString(arkStorage, BSFixedString_QEmptyString_empty) && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess)
            bResult = true;
    }
    return bResult;
}
}
}   // namespace ns_BSScript_Object_SaveEmptyObject
