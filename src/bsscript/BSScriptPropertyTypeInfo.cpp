// Functions of bsscript/BSScriptPropertyTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14276d6b0  bsscript/BSScriptPropertyTypeInfo.cpp:33
namespace ns_BSScript_Internal_AutoPropGetFunction_GetName {
struct AutoPropGetFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSScript_Internal_AutoPropGetFunction_GetName(AutoPropGetFunction* self) {
    return &self->unk18;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetName

// @f4 0x14276d6c0  bsscript/BSScriptPropertyTypeInfo.cpp:40
namespace ns_BSScript_Internal_AutoPropGetFunction_GetObjectTypeName {
struct AutoPropGetFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_Internal_AutoPropGetFunction_GetObjectTypeName(AutoPropGetFunction* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetObjectTypeName

// @f4 0x14276d6d0  bsscript/BSScriptPropertyTypeInfo.cpp:47
namespace ns_BSScript_Internal_AutoPropGetFunction_GetStateName {
extern char sEmptyStateNameC_BSScriptPropertyTypeInfo;

class BGSProcedureRangeExecState
{
public:
    const void* BSScript_Internal_AutoPropGetFunction_GetStateName() const;
};

const void* BGSProcedureRangeExecState::BSScript_Internal_AutoPropGetFunction_GetStateName() const
{
    return &sEmptyStateNameC_BSScriptPropertyTypeInfo;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetStateName

// @f4 0x14276d6e0  bsscript/BSScriptPropertyTypeInfo.cpp:54
namespace ns_BSScript_Internal_AutoPropGetFunction_GetReturnType {
// An eight-byte value returned through memory.
struct TypeInfo
{
    TypeInfo(const TypeInfo& other) : value(other.value) {}

    uint64_t value;
};

struct AutoPropGetFunction
{
    TypeInfo BSScript_Internal_AutoPropGetFunction_GetReturnType() const;

    uint8_t unk00[0x20];
    TypeInfo value; // 0x20
};

// Returns a copy of the value.
TypeInfo AutoPropGetFunction::BSScript_Internal_AutoPropGetFunction_GetReturnType() const
{
    return value;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetReturnType

// @f4 0x14276d700  bsscript/BSScriptPropertyTypeInfo.cpp:61
namespace ns_BSScript_Internal_AutoPropGetFunction_GetParamCount {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetParamCount(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetParamCount

// @f4 0x14276d710  bsscript/BSScriptPropertyTypeInfo.cpp:71
namespace ns_BSScript_Internal_AutoPropGetFunction_GetParam {
class BSFixedString;
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_atonexit(void (__cdecl* function)(void));

// An 8-byte script value: a 4-byte type tag and the payload behind it.
// src: reasoned name (BSScript value)
struct TypeInfo {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };

    // An unset value.
    TypeInfo() : typeAndFlags(0) { type = 0; }
};

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* name);

// Assigns a fixed string, keeping the interned entry alive.  src: reasoned name
extern "C" BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString* other);

// The one-time empty name, its construction flag and the destructor the exit handler runs.
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" char atexit_BSFixedString_QEmptyString_empty_address;

namespace BSScript {
namespace Internal {

// The automatic property getter of a script object.  src: RTTI
class AutoPropGetFunction {
public:
    // Virtual function slot 6.  src: RTTI
    void GetParam(uint32_t index, BSFixedString& name, TypeInfo* value) const;
};

// A property getter declares no parameters, so the caller's slots are filled
// with the shared empty name and an unset value and nothing is reported.
// src: reasoned name (the setter twin's slot reports its single argument)
void AutoPropGetFunction::GetParam(uint32_t index, BSFixedString& arsParamName, TypeInfo* arkParamType) const
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    BSFixedString_operator_assign(&arsParamName, &BSFixedString_QEmptyString_empty);
    *arkParamType = TypeInfo();
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetParam

// @f4 0x14276d790  bsscript/BSScriptPropertyTypeInfo.cpp:79
namespace ns_BSScript_Internal_AutoPropGetFunction_GetStackFrameSize {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetStackFrameSize(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetStackFrameSize

// @f4 0x14276d7a0  bsscript/BSScriptPropertyTypeInfo.cpp:86
namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsNative {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsNative

// @f4 0x14276d7b0  bsscript/BSScriptPropertyTypeInfo.cpp:93
namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsStatic {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsStatic

// @f4 0x14276d7c0  bsscript/BSScriptPropertyTypeInfo.cpp:100
namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsEmpty {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetIsEmpty

// @f4 0x14276d7d0  bsscript/BSScriptPropertyTypeInfo.cpp:107
namespace ns_BSScript_Internal_AutoPropGetFunction_GetFunctionType {
namespace BSScript {
namespace Internal { class AutoPropGetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropGetFunction*)
{
    return IFunction::FunctionType::kPropertyGetter;
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetFunctionType

// @f4 0x14276d7e0  bsscript/BSScriptPropertyTypeInfo.cpp:114
namespace ns_BSScript_Internal_AutoPropGetFunction_GetUserFlags {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetUserFlags

// @f4 0x14276d7f0  bsscript/BSScriptPropertyTypeInfo.cpp:121
namespace ns_BSScript_Internal_AutoPropGetFunction_GetDocString {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSScript_Internal_AutoPropGetFunction_GetDocString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetDocString

// @f4 0x14276d850  bsscript/BSScriptPropertyTypeInfo.cpp:128
namespace ns_BSScript_Internal_AutoPropGetFunction_InsertLocals {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void BSScript_Internal_AutoPropGetFunction_InsertLocals(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_InsertLocals

// @f4 0x14276da30  bsscript/BSScriptPropertyTypeInfo.cpp:172
namespace ns_BSScript_Internal_AutoPropGetFunction_GetSourceFilename {
extern char sNativeC;

class BGSProcedureRangeExecState
{
public:
    const void* BSScript_Internal_AutoPropGetFunction_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::BSScript_Internal_AutoPropGetFunction_GetSourceFilename() const
{
    return &sNativeC;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetSourceFilename

// @f4 0x14276da40  bsscript/BSScriptPropertyTypeInfo.cpp:181
// Clears the result and returns false.
bool BSScript_Internal_AutoPropGetFunction_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}

// @f4 0x14276da50  bsscript/BSScriptPropertyTypeInfo.cpp:191
namespace ns_BSScript_Internal_AutoPropGetFunction_GetVarNameForStackIndex {
extern const char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_operator_assign(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

uint8_t BSScript_Internal_AutoPropGetFunction_GetVarNameForStackIndex(void*, void*, void* arsVariableName)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(arsVariableName, BSFixedString_QEmptyString_empty);
    return 0;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_GetVarNameForStackIndex

// @f4 0x14276dab0  bsscript/BSScriptPropertyTypeInfo.cpp:201
namespace ns_BSScript_Internal_AutoPropGetFunction_CanBeCalledFromTasklets {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_CanBeCalledFromTasklets

// @f4 0x14276dac0  bsscript/BSScriptPropertyTypeInfo.cpp:209
namespace ns_BSScript_Internal_AutoPropGetFunction_SetCallableFromTasklets {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void BSScript_Internal_AutoPropGetFunction_SetCallableFromTasklets(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_SetCallableFromTasklets

// @f4 0x14276dad0  bsscript/BSScriptPropertyTypeInfo.cpp:217
namespace ns_BSScript_Internal_AutoPropSetFunction_GetName {
struct AutoPropSetFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSScript_Internal_AutoPropSetFunction_GetName(AutoPropSetFunction* self) {
    return &self->unk18;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetName

// @f4 0x14276dae0  bsscript/BSScriptPropertyTypeInfo.cpp:224
namespace ns_BSScript_Internal_AutoPropSetFunction_GetObjectTypeName {
struct AutoPropSetFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_Internal_AutoPropSetFunction_GetObjectTypeName(AutoPropSetFunction* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetObjectTypeName

// @f4 0x14276daf0  bsscript/BSScriptPropertyTypeInfo.cpp:231
namespace ns_BSScript_Internal_AutoPropSetFunction_GetStateName {
extern char sEmptyStateNameC_BSScriptPropertyTypeInfo;

class BGSProcedureRangeExecState
{
public:
    const void* BSScript_Internal_AutoPropSetFunction_GetStateName() const;
};

const void* BGSProcedureRangeExecState::BSScript_Internal_AutoPropSetFunction_GetStateName() const
{
    return &sEmptyStateNameC_BSScriptPropertyTypeInfo;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetStateName

// @f4 0x14276db00  bsscript/BSScriptPropertyTypeInfo.cpp:238
// src: REASONED clears the selected fields in the output object.
uint8_t* ClearOutputFieldsAt0And0(const void*, uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    return fields;
}

// @f4 0x14276db20  bsscript/BSScriptPropertyTypeInfo.cpp:245
namespace ns_BSScript_Internal_AutoPropSetFunction_GetParamCount {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetParamCount(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetParamCount

// @f4 0x14276db30  bsscript/BSScriptPropertyTypeInfo.cpp:255
namespace ns_BSScript_Internal_AutoPropSetFunction_GetParam {
extern "C" {
void BSFixedString_operator_assign(void* dest, const void* src);
void BSFixedString_ctor_char(void* dest, const void* src);
void atexit_atonexit(void* arg);
extern char sDefaultAutoSetParamNameC[];
extern char str_empty[];
extern char BSFixedString_QEmptyString_empty[];
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char atexit_BSFixedString_QEmptyString_empty_address[];
}

namespace BSScript { namespace Internal {

struct AutoPropSetFunction {
    char unk00[0x20];
    unsigned __int64 value;

    // Invoke the auto-property setter. src: RTTI vtable of AutoPropSetFunction, slot 6.
    void Invoke(int switchVal, void* dest, unsigned __int64* out);
};

} }

void BSScript::Internal::AutoPropSetFunction::Invoke(int auiParam, void* arsParamName, unsigned __int64* arkParamType)
{
    if (!auiParam) {
        BSFixedString_operator_assign(arsParamName, sDefaultAutoSetParamNameC);
        *arkParamType = this->value;
        return;
    }
    unsigned int guard = BSFixedString_QEmptyString_local_static_guard;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    BSFixedString_operator_assign(arsParamName, BSFixedString_QEmptyString_empty);
    union { unsigned __int64 value; unsigned int tag; } result;
    result.value = 0;
    result.tag = 0;
    *arkParamType = result.value;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetParam

// @f4 0x14276dbe0  bsscript/BSScriptPropertyTypeInfo.cpp:271
namespace ns_BSScript_Internal_AutoPropSetFunction_GetStackFrameSize {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetStackFrameSize(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetStackFrameSize

// @f4 0x14276dbf0  bsscript/BSScriptPropertyTypeInfo.cpp:278
namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsNative {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsNative

// @f4 0x14276dc00  bsscript/BSScriptPropertyTypeInfo.cpp:285
namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsStatic {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsStatic

// @f4 0x14276dc10  bsscript/BSScriptPropertyTypeInfo.cpp:292
namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsEmpty {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetIsEmpty

// @f4 0x14276dc20  bsscript/BSScriptPropertyTypeInfo.cpp:299
namespace ns_BSScript_Internal_AutoPropSetFunction_GetFunctionType {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropSetFunction*)
{
    return IFunction::FunctionType::kPropertySetter;
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetFunctionType

// @f4 0x14276dc30  bsscript/BSScriptPropertyTypeInfo.cpp:306
namespace ns_BSScript_Internal_AutoPropSetFunction_GetUserFlags {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropSetFunction*)
{
    return 0;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetUserFlags

// @f4 0x14276dc40  bsscript/BSScriptPropertyTypeInfo.cpp:313
namespace ns_BSScript_Internal_AutoPropSetFunction_GetDocString {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSScript_Internal_AutoPropSetFunction_GetDocString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetDocString

// @f4 0x14276dca0  bsscript/BSScriptPropertyTypeInfo.cpp:320
namespace ns_BSScript_Internal_AutoPropSetFunction_InsertLocals {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void BSScript_Internal_AutoPropSetFunction_InsertLocals(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_InsertLocals

// @f4 0x14276de90  bsscript/BSScriptPropertyTypeInfo.cpp:366
namespace ns_BSScript_Internal_AutoPropSetFunction_GetSourceFilename {
extern char sNativeC;

class BGSProcedureRangeExecState
{
public:
    const void* BSScript_Internal_AutoPropSetFunction_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::BSScript_Internal_AutoPropSetFunction_GetSourceFilename() const
{
    return &sNativeC;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetSourceFilename

// @f4 0x14276dea0  bsscript/BSScriptPropertyTypeInfo.cpp:375
// Clears the result and returns false.
bool BSScript_Internal_AutoPropSetFunction_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}

// @f4 0x14276deb0  bsscript/BSScriptPropertyTypeInfo.cpp:384
namespace ns_BSScript_Internal_AutoPropSetFunction_GetVarNameForStackIndex {
struct Object
{
    uint8_t unk00[0x10];
};

extern "C" {
extern Object sDefaultAutoSetParamNameC;
extern Object BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty_address;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(Object* self, const char* text);
void atexit_atonexit(void* object);
void BSFixedString_operator_assign(void* target, const Object* name);
}

bool BSScript_Internal_AutoPropSetFunction_GetVarNameForStackIndex(void* context, uint32_t auiIndex, void* arsVariableName)
{
    bool result = auiIndex != 0;
    if (result)
    {
        BSFixedString_operator_assign(arsVariableName, &sDefaultAutoSetParamNameC);
    }
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
        BSFixedString_operator_assign(arsVariableName, &BSFixedString_QEmptyString_empty);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_GetVarNameForStackIndex

// @f4 0x14276df40  bsscript/BSScriptPropertyTypeInfo.cpp:398
namespace ns_BSScript_Internal_AutoPropSetFunction_CanBeCalledFromTasklets {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_CanBeCalledFromTasklets

// @f4 0x14276df50  bsscript/BSScriptPropertyTypeInfo.cpp:406
namespace ns_BSScript_Internal_AutoPropSetFunction_SetCallableFromTasklets {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void BSScript_Internal_AutoPropSetFunction_SetCallableFromTasklets(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_SetCallableFromTasklets

// @f4 0x14276df60  bsscript/BSScriptPropertyTypeInfo.h:154
namespace ns_BSScript_Internal_AutoPropGetFunction_ctor {
// src: PC_PDB_2019 0x14276df60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char BSScript_Internal_AutoPropGetFunction_vftable[];

void* BSFixedString_ctor_2(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropGetFunction
{
public:
    AutoPropGetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kRetType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropGetFunction::AutoPropGetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = BSScript_Internal_AutoPropGetFunction_vftable;
    BSFixedString_ctor_2(&sObjName, asObjName);
    BSFixedString_ctor_2(&sPropName, asPropName);
    kRetType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_ctor

// @f4 0x14276dfc0  bsscript/BSScriptPropertyTypeInfo.h:216
namespace ns_BSScript_Internal_AutoPropSetFunction_ctor {
// src: PC_PDB_2019 0x14276dfc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char BSScript_Internal_AutoPropSetFunction_vftable[];

void* BSFixedString_ctor_2(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropSetFunction
{
public:
    AutoPropSetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kParamType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropSetFunction::AutoPropSetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = BSScript_Internal_AutoPropSetFunction_vftable;
    BSFixedString_ctor_2(&sObjName, asObjName);
    BSFixedString_ctor_2(&sPropName, asPropName);
    kParamType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_ctor

// @f4 0x14276e020
namespace ns_BSScript_Internal_AutoPropGetFunction_dtor {
void BSFixedString_dtor(struct FixedString* string);

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;

    ~FixedString() { BSFixedString_dtor(this); }
};

namespace BSScript
{
// Script-callable function interface.  src: RTTI
class IFunction
{
public:
    virtual ~IFunction() {}

    uint32_t refCount;  // 0x08
};
}

// A script function with its name and owning object type name.
class AutoPropGetFunction : public BSScript::IFunction
{
public:
    void BSScript_Internal_AutoPropGetFunction_dtor();

    FixedString sObjName;      // 0x10
    FixedString sPropName;  // 0x18
};

// Destructor body: releases both names, then tears down to the interface.
void AutoPropGetFunction::BSScript_Internal_AutoPropGetFunction_dtor()
{
    sPropName.~FixedString();
    sObjName.~FixedString();
    this->BSScript::IFunction::~IFunction();
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_dtor

// @f4 0x14276e050
namespace ns_BSScript_Internal_AutoPropSetFunction_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

namespace BSScript
{
    struct IFunction
    {
        virtual void unknown000();
        ~IFunction() {}
    };
}

struct AutoPropSetFunction : BSScript::IFunction
{
    uint8_t unknown008[0x8];
    BSFixedString sObjName;
    uint8_t unknown011[0x7];
    BSFixedString sPropName;
};

void BSScript_Internal_AutoPropSetFunction_dtor(AutoPropSetFunction* object)
{
    object->sPropName.~BSFixedString();
    object->sObjName.~BSFixedString();
    object->IFunction::~IFunction();
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_dtor

// @f4 0x14276e080
namespace ns_BSScript_Internal_AutoPropGetFunction_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSScript_IFunction_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct AutoPropGetFunction {
    void* vtable;
    uint64_t unk08;
    uint64_t sObjName;
    uint64_t sPropName;
};

extern "C" AutoPropGetFunction* BSScript_Internal_AutoPropGetFunction_scalar_deleting_dtor(AutoPropGetFunction* self, uint32_t flags)
{
    BSFixedString_dtor(&self->sPropName);
    BSFixedString_dtor(&self->sObjName);
    self->vtable = &BSScript_IFunction_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_scalar_deleting_dtor

// @f4 0x14276e0f0
namespace ns_BSScript_Internal_AutoPropSetFunction_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSScript_IFunction_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct AutoPropSetFunction {
    void* vtable;
    uint64_t unk08;
    uint64_t sObjName;
    uint64_t sPropName;
};

extern "C" AutoPropSetFunction* BSScript_Internal_AutoPropSetFunction_scalar_deleting_dtor(AutoPropSetFunction* self, uint32_t flags)
{
    BSFixedString_dtor(&self->sPropName);
    BSFixedString_dtor(&self->sObjName);
    self->vtable = &BSScript_IFunction_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_scalar_deleting_dtor

// @f4 0x142b48ea0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptPropertyTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptPropertyTypeInfo, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo

// @f4 0x142b48ed0  bsscript/BSScriptPropertyTypeInfo.cpp:25
class BSFixedString;

extern BSFixedString sDefaultAutoSetParamNameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sDefaultAutoSetParamNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sDefaultAutoSetParamNameC()
{
    BSFixedString_ctor_char(&sDefaultAutoSetParamNameC, "value");
    atexit_atonexit(atexit_BSScript_sDefaultAutoSetParamNameC);
}

// @f4 0x142b48f00  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptPropertyTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptPropertyTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo

// @f4 0x142b48f30  bsscript/BSScriptPropertyTypeInfo.cpp:24
class BSFixedString;

extern BSFixedString sNativeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sNativeC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sNativeC()
{
    BSFixedString_ctor_char(&sNativeC, "native");
    atexit_atonexit(atexit_BSScript_sNativeC);
}

// @f4 0x142b48f60  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptPropertyTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptPropertyTypeInfo, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo

// @f4 0x142b48f90  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptPropertyTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptPropertyTypeInfo, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo);
}

// @f4 0x142b48fc0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo

// @f4 0x142c07aa0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptPropertyTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptPropertyTypeInfo() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptPropertyTypeInfo); }

// @f4 0x142c07ab0
namespace ns_atexit_BSScript_sDefaultAutoSetParamNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultAutoSetParamNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sDefaultAutoSetParamNameC() { BSFixedString_dtor(&sDefaultAutoSetParamNameC); }
}   // namespace ns_atexit_BSScript_sDefaultAutoSetParamNameC

// @f4 0x142c07ac0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptPropertyTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptPropertyTypeInfo() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptPropertyTypeInfo); }

// @f4 0x142c07ad0
namespace ns_atexit_BSScript_sNativeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sNativeC() { BSFixedString_dtor(&sNativeC); }
}   // namespace ns_atexit_BSScript_sNativeC

// @f4 0x142c07ae0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptPropertyTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptPropertyTypeInfo() { BSFixedString_dtor(&sSelfVarNameC_BSScriptPropertyTypeInfo); }

// @f4 0x142c07af0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptPropertyTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo() { BSFixedString_dtor(&sStateVarNameC_BSScriptPropertyTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptPropertyTypeInfo

// @f4 0x142c07b00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptPropertyTypeInfo); }
