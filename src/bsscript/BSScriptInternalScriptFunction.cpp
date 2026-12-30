// Functions of bsscript/BSScriptInternalScriptFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427ac7e0  bsscript/BSScriptInternalScriptFunction.cpp:31
namespace ns_BSScript_Internal_ScriptFunction_CreationParameters_ctor {
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    void* data;
};

struct CachedString_BSFixedString_ctor {
    CachedString_BSFixedString_ctor();
    BSFixedString str;
};

union QwordDword {
    QwordDword() { q = 0; d = 0; }
    void* q;
    uint32_t d;
};

struct Part_BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable {
    Part_BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable();
    void* field00;
    void* field08;
};

struct Part_BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode {
    Part_BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode();
    void* field00;
    void* field08;
};

struct Part_BSTArrayBase_ctor {
    Part_BSTArrayBase_ctor();
    void* field00;
};

extern BSFixedString sUnknownC;

class Record_BSScript_Internal_ScriptFunction_CreationParameters_ctor {
public:
    Record_BSScript_Internal_ScriptFunction_CreationParameters_ctor();
    CachedString_BSFixedString_ctor name00;
    CachedString_BSFixedString_ctor name08;
    CachedString_BSFixedString_ctor name10;
    QwordDword field18;
    Part_BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable part20;
    uint8_t flag30;
    uint8_t flag31;
    uint8_t flag32;
    uint8_t flag33;
    uint32_t field34;
    void* field38;
    CachedString_BSFixedString_ctor name40;
    Part_BSScript_ByteCode_PackedInstructionStream_ctor_BSScriptByteCode part48;
    BSFixedString text58;
    void* field60;
    void* field68;
    uint32_t field70;
    uint32_t field74;
    Part_BSTArrayBase_ctor part78;
};

Record_BSScript_Internal_ScriptFunction_CreationParameters_ctor::Record_BSScript_Internal_ScriptFunction_CreationParameters_ctor()
    : flag30(0), text58(sUnknownC), field60(0), field68(0), field70(0)
{
}
}   // namespace ns_BSScript_Internal_ScriptFunction_CreationParameters_ctor

// @f4 0x1427ac9f0  bsscript/BSScriptInternalScriptFunction.cpp:80
namespace ns_BSScript_Internal_ScriptFunction_dtor {
struct ScriptFunction;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct VDescTable
{
	char data[0x18];
};

struct PackedInstructionStream
{
	char data[0x18];
};

struct ScriptFunction
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString k10;
	BSFixedString k18;
	BSFixedString k20;
	char pad28[0x8];
	VDescTable k30;
	PackedInstructionStream k48;
	BSFixedString k60;
	BSFixedString k68;
	char pad70[0x8];
	unsigned __int64 u78;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSScript_Internal_ScriptFunction_vftable[];
extern void* BSScript_IFunction_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ByteCode_PackedInstructionStream_dtor(void*);
void BSScript_Internal_VDescTable_dtor(void*);

void BSScript_Internal_ScriptFunction_dtor(ScriptFunction* apThis)
{
	unsigned __int64 u782 = apThis->u78;
	apThis->pVtable = BSScript_Internal_ScriptFunction_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u782, false);
	apThis->k68.~BSFixedString();
	apThis->k60.~BSFixedString();
	BSScript_ByteCode_PackedInstructionStream_dtor(&apThis->k48);
	BSScript_Internal_VDescTable_dtor(&apThis->k30);
	apThis->k20.~BSFixedString();
	apThis->k18.~BSFixedString();
	apThis->k10.~BSFixedString();
	apThis->pVtable = BSScript_IFunction_vftable;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_dtor

// @f4 0x1427acaa0  bsscript/BSScriptInternalScriptFunction.cpp:88
namespace ns_BSScript_Internal_ScriptFunction_GetName {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_Internal_ScriptFunction_GetName(ScriptFunction* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetName

// @f4 0x1427acab0  bsscript/BSScriptInternalScriptFunction.cpp:92
namespace ns_BSScript_Internal_ScriptFunction_GetObjectTypeName {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSScript_Internal_ScriptFunction_GetObjectTypeName(ScriptFunction* self) {
    return &self->unk18;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetObjectTypeName

// @f4 0x1427acac0  bsscript/BSScriptInternalScriptFunction.cpp:96
namespace ns_BSScript_Internal_ScriptFunction_GetStateName {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint8_t unk20;
};

void* BSScript_Internal_ScriptFunction_GetStateName(ScriptFunction* self) {
    return &self->unk20;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetStateName

// @f4 0x1427acad0  bsscript/BSScriptInternalScriptFunction.cpp:100
namespace ns_BSScript_Internal_ScriptFunction_GetReturnType {
// An eight-byte value returned through memory.
struct TypeInfo
{
    TypeInfo(const TypeInfo& other) : value(other.value) {}

    uint64_t value;
};

struct ScriptFunction
{
    TypeInfo BSScript_Internal_ScriptFunction_GetReturnType() const;

    uint8_t unk00[0x28];
    TypeInfo value; // 0x28
};

// Returns a copy of the value.
TypeInfo ScriptFunction::BSScript_Internal_ScriptFunction_GetReturnType() const
{
    return value;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetReturnType

// @f4 0x1427acaf0  bsscript/BSScriptInternalScriptFunction.cpp:104
namespace ns_BSScript_Internal_ScriptFunction_GetParamCount {
struct ScriptFunction {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    unsigned short unk38;
};

unsigned short BSScript_Internal_ScriptFunction_GetParamCount(ScriptFunction* self)
{
    return self->unk38;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetParamCount

// @f4 0x1427acb00  bsscript/BSScriptInternalScriptFunction.cpp:158
namespace ns_BSScript_Internal_ScriptFunction_GetParam {
struct ScriptFunction;

struct ScriptFunction
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSScript_Internal_VDescTable_GetParam(void*);

void BSScript_Internal_ScriptFunction_GetParam(ScriptFunction* apArg1)
{
    BSScript_Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetParam

// @f4 0x1427acb10  bsscript/BSScriptInternalScriptFunction.cpp:108
namespace ns_BSScript_Internal_ScriptFunction_GetStackFrameSize {
class ScriptFunction {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Base();  // slot 5
    char pad08[0x30];
    uint16_t first;  // 38
    uint16_t last;   // 3A
};

// Slot 5 plus the span last - first.
int32_t BSScript_Internal_ScriptFunction_GetStackFrameSize(ScriptFunction* object)
{
    int32_t span = object->last - object->first;
    return object->Base() + span;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetStackFrameSize

// @f4 0x1427acb40  bsscript/BSScriptInternalScriptFunction.cpp:112
namespace ns_BSScript_Internal_ScriptFunction_GetIsNative {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const ScriptFunction*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetIsNative

// @f4 0x1427acb50  bsscript/BSScriptInternalScriptFunction.cpp:116
namespace ns_BSScript_Internal_ScriptFunction_GetIsStatic {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
    uint8_t unk5A;
};

unsigned int BSScript_Internal_ScriptFunction_GetIsStatic(ScriptFunction* self) {
    return self->unk5A;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetIsStatic

// @f4 0x1427acb60  bsscript/BSScriptInternalScriptFunction.cpp:120
namespace ns_BSScript_Internal_ScriptFunction_GetIsEmpty {
struct ScriptFunction
{
    bool BSScript_Internal_ScriptFunction_GetIsEmpty() const;

    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

// Compares the field with zero.
bool ScriptFunction::BSScript_Internal_ScriptFunction_GetIsEmpty() const
{
    return value == 0;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetIsEmpty

// @f4 0x1427acb70  bsscript/BSScriptInternalScriptFunction.cpp:124
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    unsigned short unk58;
};

unsigned short BSScript_Internal_ScriptFunction_GetFunctionType(C* self)
{
    return self->unk58;
}

// @f4 0x1427acb80  bsscript/BSScriptInternalScriptFunction.cpp:129
namespace ns_BSScript_Internal_ScriptFunction_GetUserFlags {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int unk40;
};

int BSScript_Internal_ScriptFunction_GetUserFlags(ScriptFunction* self) {
    return self->unk40;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetUserFlags

// @f4 0x1427acb90  bsscript/BSScriptInternalScriptFunction.cpp:137
namespace ns_BSScript_Internal_ScriptFunction_GetDocString {
struct ScriptFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t kInstructions_pkInstructions;
    uint64_t unk58;
    uint8_t unk60;
};

void* BSScript_Internal_ScriptFunction_GetDocString(ScriptFunction* self) {
    return &self->unk60;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetDocString

// @f4 0x1427acba0  bsscript/BSScriptInternalScriptFunction.cpp:165
namespace ns_BSScript_Internal_ScriptFunction_InsertLocals {
class BSFixedString {
public:
	BSFixedString() throw();
	~BSFixedString() throw();
	const char* data;
};

namespace BSScript {
class Stack;
class StackFrame;
namespace Internal {
class ScriptFunction;
}

struct TypeInfo {
	union {
		unsigned long long rawType;
		unsigned int type;
	};
	TypeInfo() { rawType = 0; type = 0; }
};

class Variable {
public:
	TypeInfo varType;
	unsigned long long value;
	explicit Variable(const TypeInfo& t) : varType(t), value(0) {}

private:
	friend class Internal::ScriptFunction;
	void Cleanup();
};

class StackFrame {
public:
	Stack* rkParent;
};

class Stack {
public:
	unsigned int GetPageForFrame(const StackFrame* frame) const;
	Variable& GetStackFrameVariable(const StackFrame* frame, unsigned int index, unsigned int page);
};

namespace Internal {
struct VDescEntry {
	BSFixedString name;
	TypeInfo type;
};

extern VDescEntry BSScript_Internal_VDescTable_QEmpty_instance;
extern unsigned int BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern void atexit_BSScript_Internal_VDescTable_QEmpty_instance();

class VDescTable {
public:
	VDescEntry* entries;
	unsigned short paramCount;
	unsigned short totalCount;

	const VDescEntry& Get(unsigned int i) const
	{
		if (i < totalCount)
			return entries[i];
		if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1)) {
			BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
			new (&BSScript_Internal_VDescTable_QEmpty_instance) VDescEntry();
			atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
		}
		return BSScript_Internal_VDescTable_QEmpty_instance;
	}

};

class IFunction {
public:
	virtual ~IFunction();
	void* refCount;
};

class ScriptFunction : public IFunction {
public:
	BSFixedString sName;
	BSFixedString sObjName;
	BSFixedString sStateName;
	TypeInfo kRetType;
	VDescTable kDescTable;
	virtual void InsertLocals(StackFrame& arFrame) const;
};

// src: PC_PDB_2019 0x1427acba0
void ScriptFunction::InsertLocals(StackFrame& arFrame) const
{
	unsigned int page = arFrame.rkParent->GetPageForFrame(&arFrame);
	for (unsigned int i = kDescTable.paramCount; i < kDescTable.totalCount; ++i) {
		const VDescEntry& entry = kDescTable.Get(i);
		Variable local(entry.type);
		Variable& slot = arFrame.rkParent->GetStackFrameVariable(&arFrame, i, page);
		TypeInfo t = local.varType;
		local.varType = slot.varType;
		slot.varType = t;
		unsigned long long v = local.value;
		local.value = slot.value;
		slot.value = v;
		local.Cleanup();
	}
}
}
}
}   // namespace ns_BSScript_Internal_ScriptFunction_InsertLocals

// @f4 0x1427accb0  bsscript/BSScriptInternalScriptFunction.cpp:179
namespace ns_BSScript_Internal_ScriptFunction_Call {
struct Stack
{
    uint8_t unknown000[0x58];
    uint32_t uiFrames;
};

extern "C" bool BSScript_Internal_VirtualMachine_StartScriptExecution(void* context, Stack* inner);

int BSScript_Internal_ScriptFunction_Call(void* object, Stack* const& apStack, void* data, void* arkVM, bool abInScriptTasklet)
{
    Stack* inner = apStack;
    if (inner != nullptr && inner->uiFrames > 0)
    {
        if (abInScriptTasklet)
            return 1;
        return BSScript_Internal_VirtualMachine_StartScriptExecution(arkVM, inner) ? 2 : 3;
    }
    return 4;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_Call

// @f4 0x1427acd00  bsscript/BSScriptInternalScriptFunction.cpp:141
namespace ns_BSScript_Internal_ScriptFunction_GetSourceFilename {
// Stand-in for the object whose member at +0x68 is handed out by address.
struct ScriptFunction {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    uint8_t mem68;  // +0x68
};

void* BSScript_Internal_ScriptFunction_GetSourceFilename(ScriptFunction* self)
{
    return &self->mem68;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_GetSourceFilename

// @f4 0x1427acd10  bsscript/BSScriptInternalScriptFunction.cpp:212
namespace ns_BSScript_Internal_ScriptFunction_TranslateIPToLineNumber {
namespace BSScript
{
    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            int GetInstructionNumberForOffset(uint32_t auiOffset) const;

            uint32_t uiSize;            // 0x00
            uint32_t pad04;
            void* pData;                // 0x08
        };
    }

    class IFunction
    {
    public:
        virtual ~IFunction();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
        virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const = 0;   // slot 17

        volatile long uiRefCount;       // 0x08
    };

    namespace Internal
    {
        class ScriptFunction : public IFunction
        {
        public:
            virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const;

            char pad10[0x48 - 0x10];
            ByteCode::PackedInstructionStream kInstructions;    // 0x48
            char pad58[0x70 - 0x58];
            unsigned int uiLineNumberCount;                     // 0x70
            unsigned short* pLineNumbersA;                      // 0x78
        };
    }
}


// src: PC_PDB_2019 0x1427acd10
bool BSScript::Internal::ScriptFunction::TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const
{
    bool bResult = pLineNumbersA && uiLineNumberCount;
    if (bResult)
    {
        unsigned int uiLast = uiLineNumberCount - 1;
        unsigned int uiInstruction = kInstructions.GetInstructionNumberForOffset(auiIP);
        aruiLineNumber = pLineNumbersA[uiInstruction < uiLast ? uiInstruction : uiLast];
    }
    else
    {
        aruiLineNumber = 0;
    }
    return bResult;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_TranslateIPToLineNumber

// @f4 0x1427ace70  bsscript/BSScriptInternalScriptFunction.cpp:251
namespace ns_BSScript_Internal_ScriptFunction_CanBeCalledFromTasklets {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const ScriptFunction*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_ScriptFunction_CanBeCalledFromTasklets

// @f4 0x1427ace80  bsscript/BSScriptInternalScriptFunction.cpp:259
namespace ns_BSScript_Internal_ScriptFunction_SetCallableFromTasklets {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
void SetCallableFromTasklets(ScriptFunction*, bool)
{
}
}
}
}   // namespace ns_BSScript_Internal_ScriptFunction_SetCallableFromTasklets

// @f4 0x1427ace90  bssystem/BSTSmartPointer.h:112
void* BSTSmartPointer_ctor_BSScript(void** self) { *self = NULL; return self; }

// @f4 0x1427acea0
namespace ns_BSScript_Internal_ScriptFunction_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptFunction
{
    ScriptFunction* BSScript_Internal_ScriptFunction_scalar_deleting_dtor(uint32_t destructionFlags);
};

void BSScript_Internal_ScriptFunction_dtor(ScriptFunction* function);

ScriptFunction* ScriptFunction::BSScript_Internal_ScriptFunction_scalar_deleting_dtor(uint32_t destructionFlags)
{
    BSScript_Internal_ScriptFunction_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_ScriptFunction_scalar_deleting_dtor

// @f4 0x142b497f0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalScriptFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalScriptFunction, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction

// @f4 0x142b49820  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptInternalScriptFunction[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalScriptFunction, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction

// @f4 0x142b49850  bsscript/bsscriptconstants.h:45
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalScriptFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalScriptFunction, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction);
}

// @f4 0x142b49880  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalScriptFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalScriptFunction, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction

// @f4 0x142b498b0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction

// @f4 0x142b498e0  bsscript/BSScriptInternalScriptFunction.cpp:18
namespace ns_init_sUnknownC {
class BSFixedString;

extern BSFixedString sUnknownC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sUnknownC();
extern int atexit_atonexit(void (*cleanup)());

void init_sUnknownC()
{
    BSFixedString_ctor_char(&sUnknownC, "<unknown>");
    atexit_atonexit(atexit_sUnknownC);
}
}   // namespace ns_init_sUnknownC

// @f4 0x142c07de0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalScriptFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalScriptFunction() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalScriptFunction); }

// @f4 0x142c07df0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalScriptFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalScriptFunction); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalScriptFunction

// @f4 0x142c07e00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalScriptFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalScriptFunction); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalScriptFunction

// @f4 0x142c07e10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalScriptFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalScriptFunction); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalScriptFunction

// @f4 0x142c07e20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalScriptFunction); }

// @f4 0x142c07e30
namespace ns_atexit_sUnknownC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownC;
void BSFixedString_dtor(void *object);

void atexit_sUnknownC() { BSFixedString_dtor(&sUnknownC); }
}   // namespace ns_atexit_sUnknownC
