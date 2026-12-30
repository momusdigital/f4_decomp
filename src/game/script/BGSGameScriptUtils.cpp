// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include "BSScrapArray.h"
#include <functional>
#include "BSSpinLock.h"
#include <utility>
#include <cstdint>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include "shared/BSStringT.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/Scratch.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/FixedString.h"
#include "BSTSingletonImplicit.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "types/BGSNumericIDIndex.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryEventManager.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"
#include "BSTArray_inst.h"
#include "types/BGSLocation.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x141358bb0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSGameScriptUtils_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141358bd0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSGameScriptUtils_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x141358c10  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_BGSGameScriptUtils(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141358c30  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSGameScriptUtils_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141358c40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptUtils_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptUtils_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptUtils_lambda_3917b636_operator_call

// @f4 0x141358c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptUtils_lambda_4b841932_operator_call

// @f4 0x141358ce0  shared/tesforms/character/BGSBaseAlias.h:166
// An object visited by BGSGameScriptUtils_lambda_54585f80_operator_call; slot 6 is the action applied to it.
struct VisitedObject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Apply();
};

// Visitor callback: apply slot 6 to `object` when there is one; always continue (returns 1).
int32_t BGSGameScriptUtils_lambda_54585f80_operator_call(void* context, VisitedObject* object)
{
    if (object != NULL)
    {
        object->Apply();
    }
    return 1;
}

// @f4 0x141358d10  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptUtils_lambda_54585f80_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x141358d40  game/script/BGSGameScriptUtils.cpp:365
namespace ns_GameScript_SuspendedScript_Save {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void GetSize(); virtual void GetPosition(); virtual void Seek(); virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript {
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long uiRefCount;       // 0x08
};
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pVM;     // 0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {

struct SuspendedScript
{
    bool Save(BSStorage& arkStorage) const;

    unsigned int uiStackID;                 // 0x00
    BSScript::IVirtualMachine* pVM;         // 0x08
};

// src: PC_PDB_2019 0x141358d40
bool SuspendedScript::Save(BSStorage& arkStorage) const
{
    BSScript::IVirtualMachine* vm = 0;
    BSScript::IVirtualMachine* src = BSTSingletonSDMBase_pinstanceS_GameVM->pVM;
    if (src)
    {
        vm = src;
        AtomicIncrement(&vm->uiRefCount);
    }
    bool result;
    if (vm == pVM)
    {
        if (arkStorage.Write(uiStackID) == BSStorageDefs::kNone)
            result = true;
        else
            result = false;
    }
    else
    {
        result = false;
    }
    if (vm && AtomicDecrement(&vm->uiRefCount) == 0)
        delete vm;
    return result;
}

}
}   // namespace ns_GameScript_SuspendedScript_Save

// @f4 0x141358e00  game/script/BGSGameScriptUtils.cpp:376
namespace ns_GameScript_SuspendedScript_Load {
extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;

struct IVirtualMachine {
    void** vtable;
    volatile long refCount;
};

struct SuspendedScript {
    uint32_t unk00;
    IVirtualMachine* unk08;
};

struct Vtbl {
    void* unk00[4];
    int (*unk20)(void* self, int a, void* out);
};

extern "C" bool GameScript_SuspendedScript_Load(SuspendedScript* self, void* akStorage)
{
    void* rax = BSTSingletonSDMBase_pinstanceS_GameVM;
    IVirtualMachine* rcx = self->unk08;
    IVirtualMachine* r8 = *reinterpret_cast<IVirtualMachine**>(
        reinterpret_cast<uint8_t*>(rax) + 0xb0);
    if (r8 != rcx) {
        if (r8 != nullptr) {
            _InterlockedIncrement(&r8->refCount);
        }
        self->unk08 = r8;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                reinterpret_cast<void(*)(void*, int)>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(akStorage);
    uint32_t out;
    int edx = vtbl->unk20(akStorage, 4, &out);
    if (edx == 0) {
        self->unk00 = out;
    }
    return edx == 0;
}
}   // namespace ns_GameScript_SuspendedScript_Load

// @f4 0x141358e80  game/script/BGSGameScriptUtils.cpp:386
namespace ns_GameScript_SaveSuspendedScriptArray {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline bool WriteData(T aData)
	{
		BSStorageDefs::ErrorCode e;
		if (UseStreamBuffer && upStreamBuffer)
		{
			e = PrepareStreamBuffer(sizeof(T));
			if (e == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			e = Write(sizeof(T), &aData);
		return e == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned int size() const { return BSTArrayBase::size; }
	T* data() const { return (T*)A::data; }
};

namespace GameScript
{
	struct SuspendedScript
	{
		bool Save(BSStorage& arStorage) const;
		char pad[0x10];
	};

	struct It
	{
		const SuspendedScript* p;
		It(const SuspendedScript* a) : p(a) {}
		bool operator!=(const It& o) const { return p != o.p; }
		void operator++() { ++p; }
		const SuspendedScript& operator*() const { return *p; }
	};

	// src: PC_PDB_2019 0x141358e80
	bool SaveSuspendedScriptArray(BSStorage& arkStorage, BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator> const& akSuspendedScripts)
	{
		bool bResult = arkStorage.WriteData(akSuspendedScripts.size());
		if (bResult)
		{
			bool bOk = true;
			unsigned int n = akSuspendedScripts.size();
			const SuspendedScript* b = !n ? 0 : akSuspendedScripts.data();
			const SuspendedScript* e = !n ? 0 : akSuspendedScripts.data() + n;
			if (b != e)
			{
				bOk = true;
				do
				{
					if (!b->Save(arkStorage))
					{
						bOk = false;
						break;
					}
					++b;
				} while (b != e);
			}
			bResult = bOk;
		}
		return bResult;
	}
}
}   // namespace ns_GameScript_SaveSuspendedScriptArray

// @f4 0x141359110  game/script/BGSGameScriptUtils.cpp:424
namespace ns_GameScript_LogFormError_TESForm {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359110
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogFormError_TESForm(
    const BGSBaseAlias* apObj,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apObj;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace ns_GameScript_LogFormError_TESForm

// @f4 0x1413591a0  game/script/BGSGameScriptUtils.cpp:451
namespace ns_GameScript_LogFormError_ushort {
struct Object;

struct Vtable {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(void* self, void* message, uint32_t stackId, uint32_t severity);
};

struct IVirtualMachine {
    Vtable* vtable;
};

struct LambdaState {
    const Object* form;
    uint16_t uniqueId;
    LambdaState* self;
    const char* error;
};

struct Object3 {
    uint64_t unk00;
};

struct Object4 {
    void* vtablePtr;
    void* callback;
    Object3 text;
};

struct CombinedFrame {
    LambdaState state;
    Object4 message;
};

extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    void GameScript_LogFormError_TESForm(const Object* form, const char* error, IVirtualMachine* vm, uint32_t stackId, uint32_t severity);
    void BSScript_ICachedErrorMessage_ctor(Object4* message);
    void BSFixedString_ctor(Object3* text);
    void BSFixedString_dtor(Object3* text);
    void BSScript_ICachedErrorMessage_dtor(Object4* message);
}

void GameScript_LogFormError_ushort(const Object* apFormOrContainer, uint16_t aUniqueID, const char* apError, IVirtualMachine* apVM, uint32_t aStackID, uint32_t aSeverity)
{
    if (aUniqueID == 0)
        GameScript_LogFormError_TESForm(apFormOrContainer, apError, apVM, aStackID, aSeverity);
    else {
        CombinedFrame frame;
        frame.state.form = apFormOrContainer;
        frame.state.uniqueId = aUniqueID;
        frame.state.self = &frame.state;
        frame.state.error = apError;

        BSScript_ICachedErrorMessage_ctor(&frame.message);
        frame.message.vtablePtr = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
        frame.message.callback = &frame.state.self;
        BSFixedString_ctor(&frame.message.text);

        apVM->vtable->unk1e0(apVM, &frame.message, aStackID, aSeverity);

        BSFixedString_dtor(&frame.message.text);
        BSScript_ICachedErrorMessage_dtor(&frame.message);
    }
}
}   // namespace ns_GameScript_LogFormError_ushort

// @f4 0x141359260  game/script/BGSGameScriptUtils.cpp:476
namespace ns_GameScript_LogFormError_RefrOrInventoryObj {
extern "C" void GameScript_LogFormError_TESForm(void* self, void* a, void* b, uint32_t c, uint32_t d);
extern "C" void GameScript_LogFormError_ushort(void* a, uint16_t b, void* c, void* d, uint32_t e, uint32_t f);

struct RefrOrInventoryObj {
    void* pRef;
    void* pContainer;
    uint16_t usUniqueID;
};

extern "C" void GameScript_LogFormError_RefrOrInventoryObj(RefrOrInventoryObj* aObj, void* asError, void* apVM, uint32_t auiStackID, uint32_t aeSeverity)
{
    void* p = aObj->pRef;
    if (p != nullptr) {
        GameScript_LogFormError_TESForm(p, asError, apVM, auiStackID, aeSeverity);
        return;
    }
    GameScript_LogFormError_ushort(aObj->pContainer, aObj->usUniqueID, asError, apVM, auiStackID, aeSeverity);
}
}   // namespace ns_GameScript_LogFormError_RefrOrInventoryObj

// @f4 0x1413592b0  game/script/BGSGameScriptUtils.cpp:491
namespace ns_GameScript_LogFormError_FormOrInventoryObj {
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal };
}
}

namespace GameScript {

class FormOrInventoryObj
{
public:
    TESForm* GetForm() const;
    TESObjectREFR* GetContainer() const;
    uint16_t GetUniqueID() const;

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

void LogFormError(const TESForm* aForm, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const TESForm* aForm, uint16_t aUniqueID, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413592b0
void LogFormError(const FormOrInventoryObj& aObj, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity)
{
    TESForm* form = aObj.GetForm();
    if (form)
        LogFormError(form, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError((const TESForm*)aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

}
}   // namespace ns_GameScript_LogFormError_FormOrInventoryObj

// @f4 0x141359350  game/script/BGSGameScriptUtils.cpp:507
namespace ns_GameScript_LogAliasError {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359350
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogAliasError(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace ns_GameScript_LogAliasError

// @f4 0x1413593e0  game/script/BGSGameScriptUtils.cpp:533
namespace ns_GameScript_LogHandleError {
namespace BSScript
{
    class IVirtualMachine;

    class ErrorLogger
    {
    public:
        enum Severity : int;
    };
}

struct HandleCapture
{
    BSScript::IVirtualMachine* vm;
    uint64_t handle;
};

struct ErrorFormatter
{
    HandleCapture* object;
    const char* error;
};

struct CachedHandleError
{
    const void* vtable;
    ErrorFormatter* formatter;
    const void* cachedString;
};

struct VirtualMachineMethods
{
    void* precedingMethods[60];
    void (*reportError)(BSScript::IVirtualMachine*, CachedHandleError&, uint32_t,
                        BSScript::ErrorLogger::Severity);
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        const VirtualMachineMethods* methods;
    };
}

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedHandleError* message);
void BSScript_ICachedErrorMessage_dtor(CachedHandleError* message);
void BSFixedString_ctor(const void** string);
void BSFixedString_dtor(const void** string);

namespace GameScript
{
    // src: PC_PDB_2019 0x1413593e0
    void LogHandleError(uint64_t aObjHandle, const char* apError, BSScript::IVirtualMachine* apVM,
                        uint32_t aStackID, BSScript::ErrorLogger::Severity aSeverity)
    {
        HandleCapture object;
        object.handle = aObjHandle;
        object.vm = apVM;
        ErrorFormatter formatter = { &object, apError };

        CachedHandleError message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
        message.formatter = &formatter;
        BSFixedString_ctor(&message.cachedString);
        apVM->methods->reportError(apVM, message, aStackID, aSeverity);
        BSFixedString_dtor(&message.cachedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_LogHandleError

// @f4 0x141359470  game/script/BGSGameScriptUtils.cpp:547
namespace ns_GameScript_WriteFormIDToSave {
struct Result
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
};

class BSStorage
{
public:
    virtual void unknown000();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int kind, Result* result);
};

void BGSNumericIDIndex_SetNumericID(Result* result);

bool GameScript_WriteFormIDToSave(BSStorage* object)
{
    Result result = {0, 0, 0};
    BGSNumericIDIndex_SetNumericID(&result);
    return object->Write(3, &result) == 0;
}
}   // namespace ns_GameScript_WriteFormIDToSave

// @f4 0x1413594c0  game/script/BGSGameScriptUtils.cpp:559
namespace ns_GameScript_ReadFormIDFromSave {
class BSStorage
{
public:
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(uint32_t auiSize, void* apBuffer) const;   // slot 4
};

class BGSNumericIDIndex
{
public:
    uint32_t GetNumericID();
    uint8_t ucData[3];
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        uint32_t GetSaveRemappedFormID(uint32_t auiFormID) const;
    };
}

class GameVM
{
public:
    char pad[0x1e0];
    GameScript::HandlePolicy HandlePolicyInst;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
    bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

// src: PC_PDB_2019 0x1413594c0
bool GameScript::ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID)
{
    BGSNumericIDIndex index;
    index.ucData[0] = 0;
    index.ucData[1] = 0;
    index.ucData[2] = 0;
    bool bSuccess = aStorage.Read(3, &index) == 0;
    if (bSuccess)
        arFormID = BSTSingletonSDMBase_pinstanceS_GameVM->HandlePolicyInst.GetSaveRemappedFormID(index.GetNumericID());
    return bSuccess;
}
}   // namespace ns_GameScript_ReadFormIDFromSave

// @f4 0x141359530  game/script/BGSGameScriptUtils.cpp:576
// Reads a three-byte packed value from the load stream and, when the read succeeds, stores its decoded form in
// a_out. Returns whether the read succeeded.

struct Packed24
{
	uint8_t byte0;  // 00
	uint8_t byte1;  // 01
	uint8_t byte2;  // 02

	uint32_t BGSNumericIDIndex_GetNumericID() const;
};

struct LoadStream
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);

	bool GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out);
};

bool LoadStream::GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out)
{
	Packed24 packed;
	packed.byte0 = 0;
	packed.byte1 = 0;
	packed.byte2 = 0;
	bool ok = Read(3, &packed) == 0;
	if (ok)
		*a_out = packed.BGSNumericIDIndex_GetNumericID();
	return ok;
}

// @f4 0x14135b680  game/script/BGSGameScriptUtils.cpp:852
namespace ns_GameScript_DetectionLOSToTarget {

class TESFileArray;
struct TESObjectREFR
{
    void* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    Actor* AsActor()
    {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;

bool PlayerCharacter_HasLOSToTarget(Actor* actor, TESObjectREFR* target, bool& valid);
bool Actor_RequestLOS(Actor* actor, Actor* target, uint32_t interaction);

bool GameScript_DetectionLOSToTarget(Actor* apActorViewer, TESObjectREFR* apTargetRefr, bool& arbPickPerformed)
{
    arbPickPerformed = false;
    if (apActorViewer && apTargetRefr)
    {
        if (apActorViewer == TESObjectREFR_pPlayerRefr)
        {
            return PlayerCharacter_HasLOSToTarget(pPlayer_2, apTargetRefr, arbPickPerformed);
        }
        Actor* targetActor = apTargetRefr->AsActor();
        if (targetActor)
        {
            arbPickPerformed = true;
            return Actor_RequestLOS(apActorViewer, targetActor, DETECTION_PRIORITY_NORMAL);
        }
    }
    return false;
}
}   // namespace ns_GameScript_DetectionLOSToTarget

// @f4 0x14135ba10  game/script/BGSGameScriptUtils.cpp:981
namespace ns_GameScript_LoadObjectReferenceHandle {
// src: PDB 1.10.155
struct BSStorage;

// src: PDB 1.10.155
struct BSStorageVtbl
{
    char pad[0x20];
    unsigned int (*Read)(BSStorage* self, unsigned __int64 size, unsigned char* dst);
};

// src: PDB 1.10.155
struct BSStorage
{
    BSStorageVtbl* vtable;
};


// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;
};

struct TESForm;

// src: PDB 1.10.155
struct TESFormVtbl
{
    char pad[0x198];
    TESObjectREFR* (*IsReference_2)(TESForm* self);
};

// src: PDB 1.10.155
struct TESForm
{
    TESFormVtbl* vtable;
};

// GetNumericID // src: PDB 1.10.155
extern unsigned int BGSNumericIDIndex_GetNumericID(BGSNumericIDIndex* index);

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;

// GetSaveRemappedFormID // src: PDB 1.10.155
extern unsigned int GameScript_HandlePolicy_GetSaveRemappedFormID(void* handlePolicy, unsigned int numericId);

// GetFormByNumericID // src: PDB 1.10.155
extern TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// GetHandle // src: PDB 1.10.155
extern BSPointerHandle* TESObjectREFR_GetHandle(TESObjectREFR* reference, BSPointerHandle* handle);

// GameScript::LoadObjectReferenceHandle // src: PDB 1.10.155
bool GameScript_LoadObjectReferenceHandle(BSStorage* aStorage, BSPointerHandle* arObj, bool* arDataValid)
{
    BSStorageVtbl* vtable = aStorage->vtable;
    BGSNumericIDIndex numericId;
    numericId.cData1 = 0;
    numericId.cData2 = 0;
    numericId.cData3 = 0;
    unsigned int status = vtable->Read(aStorage, 3, (unsigned char*)&numericId);
    bool readOk = status == 0;

    if (readOk)
    {
        unsigned int numericID = BGSNumericIDIndex_GetNumericID(&numericId);
        void* handlePolicy = (void*)(BSTSingletonSDMBase_pinstanceS_GameVM + 0x1e0);
        unsigned int savedFormId = GameScript_HandlePolicy_GetSaveRemappedFormID(handlePolicy, numericID);
        if (savedFormId != 0)
        {
            TESForm* form = TESForm_GetFormByNumericID(savedFormId);
            bool valid = form != nullptr;
            if (valid)
            {
                TESObjectREFR* reference = form->vtable->IsReference_2(form);
                if (reference != nullptr)
                    arObj->iBits = TESObjectREFR_GetHandle(reference, (BSPointerHandle*)&numericId)->iBits;
                else
                    valid = false;
            }
            *arDataValid = *arDataValid && valid;
        }
    }
    return readOk;
}
}   // namespace ns_GameScript_LoadObjectReferenceHandle

// @f4 0x14135bec0  game/script/BGSGameScriptUtils.cpp:1051
namespace ns_GameScript_SortBySaveIDFunctor_operator_call {
struct Object;
struct Object2;
struct IVMSaveLoadInterface;
struct Object4;

struct Object
{
    void* m0;
};

struct Object2
{
    IVMSaveLoadInterface* m0;
};

struct IVMSaveLoadInterface
{
    virtual void vf0();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void* GetSaveHandleForObject(void*);
};

struct Object4
{
    void* m0;
};

int GameScript_SortBySaveIDFunctor_operator_call(Object2* apArg1, Object* apObj1, Object4* apObj2)
{
    void* result = apArg1->m0->GetSaveHandleForObject(apObj1->m0);
    void* hoist0 = apObj2->m0;
    void* result2 = apArg1->m0->GetSaveHandleForObject(hoist0);
    int result3 = 0;
    if ((unsigned __int64)(void*)result < (unsigned __int64)(void*)result2)
    {
        result3 = -1;
    }
    else if ((unsigned __int64)(void*)result > (unsigned __int64)(void*)result2)
    {
        result3 = 1;
    }
    return result3;
}
}   // namespace ns_GameScript_SortBySaveIDFunctor_operator_call

// @f4 0x14135bf30  game/script/BGSGameScriptUtils.cpp:1068
namespace ns_GameScript_SaveEmptyMap {
struct StreamBuffer
{
    uint8_t unknown000[0x10];
    int* pHead;
};

class BSStorage
{
public:
    virtual void unknown000();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

int BSStorage_PrepareStreamBuffer(BSStorage* object, int count);

bool GameScript_SaveEmptyMap(BSStorage& object)
{
    int value = 0;
    if (object.UseStreamBuffer == 0 || object.upStreamBuffer == 0)
        return object.Write(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(&object, 4);
    if (result == 0)
    {
        StreamBuffer* buffer = object.upStreamBuffer;
        *buffer->pHead = value;
        ++buffer->pHead;
    }
    return result == 0;
}
}   // namespace ns_GameScript_SaveEmptyMap

// @f4 0x14135bfb0  game/script/BGSGameScriptUtils.cpp:1077
namespace ns_GameScript_SaveEmptySet {
struct StreamBuffer
{
    uint8_t unknown000[0x10];
    int* pHead;
};

class BSStorage
{
public:
    virtual void unknown000();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

int BSStorage_PrepareStreamBuffer(BSStorage* object, int count);

bool GameScript_SaveEmptySet(BSStorage& object)
{
    int value = 0;
    if (object.UseStreamBuffer == 0 || object.upStreamBuffer == 0)
        return object.Write(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(&object, 4);
    if (result == 0)
    {
        StreamBuffer* buffer = object.upStreamBuffer;
        *buffer->pHead = value;
        ++buffer->pHead;
    }
    return result == 0;
}
}   // namespace ns_GameScript_SaveEmptySet

// @f4 0x14135c030  game/script/BGSGameScriptUtils.cpp:345
namespace ns_GameScript_GetPositionWithNode {
// src: PC_PDB_2019 0x14135c030
// GameScript::(anonymous)::GetPositionWithNode: the world position of a named node in a reference's 3D, or the
// reference's own position when the node name is empty or the node is not found.


// src: modding community (NiPoint3A: 16-byte aligned point)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3A& kPt) { _mm_store_ps(&x, _mm_load_ps(&kPt.x)); }
    NiPoint3A& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

// src: NetImmerse (NiTransform)
class NiTransform
{
public:
    float rotate[3][4];     // 00
    NiPoint3 translate;     // 30
    float scale;            // 3c
};

// src: NetImmerse (NiAVObject)
class NiAVObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);    // 2e

    char unk08[0x68];
    NiTransform world;  // 70
};

// src: PC_PDB_2019 (OBJ_REFR)
class TESBoundObject;
class OBJ_REFR
{
public:
    NiPoint3A angle;        // 00
    NiPoint3A location;     // 10
    TESBoundObject* objectReference;  // 20
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 8b

    char unk08[0xb8];
    OBJ_REFR data;  // c0
};

// Defined in an anonymous namespace inside GameScript in the original.
namespace GameScript {

    NiPoint3 GetPositionWithNode(const TESObjectREFR& aRefr, const BSFixedString& asNode)
    {
        NiPoint3A retVal = aRefr.data.location;
        if (asNode.QLength())
        {
            NiAVObject* p3D = aRefr.Get3D(false);
            if (p3D)
            {
                NiAVObject* pNode = p3D->GetObjectByName(asNode);
                if (pNode)
                    retVal = pNode->world.translate;
            }
        }
        return retVal;
    }

}
}   // namespace ns_GameScript_GetPositionWithNode

// @f4 0x14135c1d0  game/script/BGSGameScriptUtils.cpp:459
namespace ns_BGSGameScriptUtils_lambda_c5ed8583_operator_call {
struct Form
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

struct EventKey
{
    Form* form;       // 0x00
    uint16_t type;              // 0x08
};

class HandlePolicy
{
public:
    virtual void Unknown00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void Send(void* event, void* argument);   // 0x78
};

struct Manager
{
    char pad000[0x1e0];
    HandlePolicy sink;        // 0x1E0
};

extern Manager* BSTSingletonSDMBase_pinstanceS_GameVM;

void* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t type, uint32_t formID);

// Builds the event for the key's type and form ID and sends it to the manager's sink with the argument.
void BGSGameScriptUtils_lambda_c5ed8583_operator_call(EventKey* key, void* arName)
{
    HandlePolicy* sink = &BSTSingletonSDMBase_pinstanceS_GameVM->sink;
    uint32_t formID = key->form ? key->form->formID : 0;
    void* event = GameScript_HandlePolicy_GetHandleForInventoryID(key->type, formID);
    sink->Send(event, arName);
}
}   // namespace ns_BGSGameScriptUtils_lambda_c5ed8583_operator_call

// @f4 0x14135c320  game/script/BGSGameScriptUtils.cpp:535
namespace ns_BGSGameScriptUtils_lambda_669174e3_operator_call {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct IObjectHandlePolicy {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void Apply(void* a, void* b);
};

struct IVirtualMachine {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual IObjectHandlePolicy* GetTarget();
};

struct Owner_BGSGameScriptUtils_lambda_669174e3_operator_call {
    IVirtualMachine* source;  // +0x00
    void* value;                   // +0x08
};

void BGSGameScriptUtils_lambda_669174e3_operator_call(Owner_BGSGameScriptUtils_lambda_669174e3_operator_call* owner, void* arName)
{
    ContextSave context(0x12);
    IObjectHandlePolicy* target = owner->source->GetTarget();
    target->Apply(owner->value, arName);
    context.Restore();
}
}   // namespace ns_BGSGameScriptUtils_lambda_669174e3_operator_call

// @f4 0x14135c3b0  game/script/BGSGameScriptUtils.cpp:1107
namespace ns_BGSGameScriptUtils_lambda_3f05b228_operator_call {
// Describes a tracked quest for the debug display: formats "Quest <name> (<form id>) being tracked..." into a
// 1 KB stack string (BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF) and stores it in the given BSFixedString. Real names unknown.

extern const char str_empty[];   // ""

// src: symbol map (BSFixedString assignment from a C string is bound)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A string with a 1 KB inline buffer for formatted text (name unknown).
struct DebugString
{
    DebugString() : text(0), length(0) {}
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...);   // printf into the buffer
    const char* c_str() const { return text ? text : str_empty; }

    char buffer[0x400];   // 000
    char* text;           // 400
    uint32_t length;      // 408
};

class TESQuest
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName() const;   // slot 58

    char unk08[0x14 - 0x08];
    uint32_t formID;   // 14
};

struct QuestTracker
{
    void Describe(BSFixedString& description);

    TESQuest* quest;   // 00
};

void QuestTracker::Describe(BSFixedString& arError)
{
    DebugString buffer;
    TESQuest* trackedQuest = quest;
    uint32_t formID = trackedQuest->formID;
    buffer.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("Quest %s (%08X) being tracked...", trackedQuest->GetName(), formID);
    arError = buffer.c_str();
}
}   // namespace ns_BGSGameScriptUtils_lambda_3f05b228_operator_call

// @f4 0x14135c440  game/script/BGSGameScriptUtils.cpp:1116
namespace ns_BGSGameScriptUtils_lambda_336031de_operator_call {
extern const char str_empty[]; // ""
extern const char str_Form_s_08X_is_not_a_quest_and_cannot_be[]; // the "%s (%08X)"-style form format

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	void* pData;
};



class TESForm
{
public:
	virtual void V00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V05();
	virtual void V06();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual const char* GetFormEditorID() const;

	char pad08[0x14 - 0x8];
	unsigned int uiFormID;
};

// The error carries the form it is about.
struct FormError
{
	TESForm* pForm;
};

// src: PC_PDB_2019 0x14135c440 (Game/Script/BGSGameScriptUtils.cpp); formats the form named in an error
void BGSGameScriptUtils_lambda_336031de_operator_call(const FormError& arError, BSFixedString& arText)
{
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
	TESForm* pForm = arError.pForm;
	const unsigned int uiFormID = pForm->uiFormID;
	buffer.SPrintF(str_Form_s_08X_is_not_a_quest_and_cannot_be, pForm->GetFormEditorID(), uiFormID);
	arText = buffer.c_str();
}
}   // namespace ns_BGSGameScriptUtils_lambda_336031de_operator_call

// @f4 0x14135c4d0  game/script/BGSGameScriptUtils.cpp:1126
namespace ns_BGSGameScriptUtils_lambda_b3124df4_operator_call {
struct Name;

// A fixed text buffer with the formatted result.  src: reasoned name
struct TextBuffer {
    char data[0x400];
    const char* text;
    uint32_t length;
};

// src: string "Cannot convert ..."
extern const char str_Cannot_convert_s_to_a_form_for_quest_tra[];
// The empty string.  src: reasoned name
extern const char str_empty[];

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer* buffer, const char* format, const char* value);
void BSFixedString_operator_shl(Name* name, const char* text);

// Sets the name to the "cannot convert" warning for the given text.
void BGSGameScriptUtils_lambda_b3124df4_operator_call(const char* const* value, Name* arError)
{
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Cannot_convert_s_to_a_form_for_quest_tra, *value);
    BSFixedString_operator_shl(arError, buffer.text ? buffer.text : str_empty);
}
}   // namespace ns_BGSGameScriptUtils_lambda_b3124df4_operator_call

// @f4 0x14135c540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptUtils_lambda_02b7b793_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool BGSGameScriptUtils_lambda_02b7b793_operator_call(void* const* object);
};

bool LocalVisitor::BGSGameScriptUtils_lambda_02b7b793_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_BGSGameScriptUtils_lambda_02b7b793_operator_call

// @f4 0x14135c5c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptUtils_lambda_4d51ef46_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptUtils_lambda_4d51ef46_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptUtils_lambda_4d51ef46_operator_call

// @f4 0x14135c630  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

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

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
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
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(const void* form, IVirtualMachine* arVM)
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
            if (arVM->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils

// @f4 0x14135ca90  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, ObjectTypeInfo** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, ObjectTypeInfo** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, ObjectTypeInfo** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual IObjectHandlePolicy* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeDesc* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeDesc* result, ObjectTypeInfo** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils(ObjectTypeInfo** object, void* name, IObjectHandlePolicy* factory, IVirtualMachine* context);
TypeDesc* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, ObjectTypeInfo** object);
int BSScript_Object_DecRef(ObjectTypeInfo* object);
void BSScript_Object_dtor(ObjectTypeInfo* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(ObjectTypeInfo* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* name, IVirtualMachine* arVM)
{
    Variable result;
    if (name != 0) {
        ObjectTypeInfo* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (arVM->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectTypeInfo* pnewObj = 0;
        void* handle = arVM->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!arVM->slot_1f(handle, key, 0, &pnewObj, false)) {
            if (arVM->slot_17(&info->field_10, &pnewObj)) {
                if (pnewObj != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils(&pnewObj, name, arVM->slot_33(), arVM);
            }
        }
        if (pnewObj != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        ReleaseObject(pnewObj);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils

// @f4 0x14135cf10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptUtils_lambda_20fdb143_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptUtils_lambda_20fdb143_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptUtils_lambda_20fdb143_operator_call

// @f4 0x14135cf30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptUtils_lambda_20fdb143_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptUtils_lambda_20fdb143_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptUtils_lambda_20fdb143_helper_func_cdecl

// @f4 0x14135cf80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptUtils_lambda_13ab586e_operator_call {
struct ScriptObjectEntry
{
    char unk00[0xc];
    volatile unsigned int uiFlags;  // 0C, state in bits 28-30
};

struct ScriptObjectManager;
extern ScriptObjectManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* pkList, ScriptObjectEntry* pkEntry);

bool BGSGameScriptUtils_lambda_13ab586e_operator_call(void*, ScriptObjectEntry* const& aHandle)
{
    ScriptObjectEntry* pkObj = aHandle;
    char* pkMgr = (char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int uiState = pkObj->uiFlags & 0x70000000;
    if (uiState == 0x10000000 || uiState == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(pkMgr + 0x100, pkObj);
        uiState = pkObj->uiFlags;  // the state is re-read after the call; the value goes unused
    }
    return true;
}
}   // namespace ns_BGSGameScriptUtils_lambda_13ab586e_operator_call

// @f4 0x14135cfd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptUtils_lambda_13ab586e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptUtils_lambda_13ab586e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptUtils_lambda_13ab586e_helper_func_cdecl

// @f4 0x14135d490  game/script/BGSGameScriptUtils.cpp:324
namespace ns_BGSGameScriptUtils_lambda_7294799d_operator_call {
// src: PC_PDB_2019 0x14135d490

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern char str_empty[];
    void BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(void*, const char*, const char*, const char*);
    void BSFixedString_ctor(void*);
    void BSFixedString_dtor(void*);
    void BSFixedString_operator_shl(void*, const char*);
    const char* BSFixedString_QString(const void*);
}

struct ErrorBuffer {
    char data[520];
    const char* ptr;
    uint32_t length;
};

struct IObjectHandlePolicy;
struct IVirtualMachine;

struct Holder {
    IVirtualMachine* object;
    const char* name;
};

struct IVirtualMachine {
    virtual void p00(), p01(), p02(), p03(), p04(), p05(), p06(), p07(), p08(), p09();
    virtual void p10(), p11(), p12(), p13(), p14(), p15(), p16(), p17(), p18(), p19();
    virtual void p20(), p21(), p22(), p23(), p24(), p25(), p26(), p27(), p28(), p29();
    virtual void p30(), p31(), p32(), p33(), p34(), p35(), p36(), p37(), p38(), p39();
    virtual void p40(), p41(), p42(), p43(), p44(), p45(), p46(), p47(), p48(), p49();
    virtual void p50();
    virtual IObjectHandlePolicy* getMessage();
    const char* name;
};

struct IObjectHandlePolicy {
    virtual void q00(), q01(), q02(), q03(), q04(), q05(), q06(), q07(), q08(), q09();
    virtual void q10(), q11(), q12(), q13(), q14();
    virtual void format(const char*, BSFixedString&);
};

struct Captures {
    Holder* holder;
    const char* name;
};

void BGSGameScriptUtils_lambda_7294799d_operator_call(Captures* self, BSFixedString& arMessage)
{
    BSFixedString messageBuffer;
    BSFixedString_ctor(&messageBuffer);

    Holder* holder = self->holder;
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 18;

    IObjectHandlePolicy* messageObject = holder->object->getMessage();
    messageObject->format(holder->name, messageBuffer);

    etMemContextS = previousContext;

    char objectName[260];
    strncpy_s(objectName, sizeof(objectName), self->name, sizeof(objectName) - 1);

    objectName[259] = 0;
    ErrorBuffer errorBuffer;
    errorBuffer.ptr = 0;
    errorBuffer.length = 0;

    const char* messageText = BSFixedString_QString(&messageBuffer);
    BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(&errorBuffer, "%s: %s.", messageText, objectName);

    const char* text = errorBuffer.ptr ? errorBuffer.ptr : str_empty;
    BSFixedString_operator_shl(&arMessage, text);

    errorBuffer.ptr = 0;
    BSFixedString_dtor(&messageBuffer);
}
}   // namespace ns_BGSGameScriptUtils_lambda_7294799d_operator_call

// @f4 0x14135d5b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* shared;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->slot_60(&shared->field_10, &value)) {
        void* item = akHandlePolicy->slot_38(0x40, akCObj);
        if (akHandlePolicy->slot_08(value, item) || item == akHandlePolicy->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils

// @f4 0x14135d680  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils {
// Binds a script object to the handle of a native object: if the virtual machine knows the object's script type
// and the handle is of that type (or empty), the bind policy attaches the object to the handle.

class ObjectTypeInfo
{
public:
	virtual ~ObjectTypeInfo();

	long uiRefCount;       // 08
	BSFixedString name;  // 10
};

struct ScriptTypeInfoRef
{
	ScriptTypeInfoRef(const ScriptTypeInfoRef& a_rhs) :
		ptr(0)
	{
		if (a_rhs.ptr) {
			ptr = a_rhs.ptr;
			_InterlockedIncrement(&ptr->uiRefCount);
		}
	}

	void Release()
	{
		if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
			delete ptr;
	}

	ObjectTypeInfo* ptr;
};

struct Object
{
	uint64_t unk00;          // 00
	ScriptTypeInfoRef type;  // 08
};

struct ScriptObjectPtr
{
	Object* ptr;  // 00
};

class IObjectHandlePolicy
{
public:
	virtual ~IObjectHandlePolicy();
	virtual bool HandleIsType(uint32_t a_typeID, uint64_t a_handle);
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual uint64_t EmptyHandle();
	virtual uint64_t GetHandleForObject(uint32_t a_typeID, const void* a_object);
};

struct ObjectBindPolicy
{
	void BSScript_ObjectBindPolicy_BindObject(ScriptObjectPtr& a_object, uint64_t a_handle);
};

class IVirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void ReloadType();
	virtual void CreateStruct();
	virtual void MoveBoundObjects();
	virtual void AddEventRelay();
	virtual void IsWaitingOnLatent();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual bool GetScriptObjectType(const BSFixedString& a_name, uint32_t& a_typeID);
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
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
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
	virtual void Unk198();
	virtual void Unk1A0();
	virtual ObjectBindPolicy* GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(ScriptObjectPtr& a_object, const void* akCObj, IObjectHandlePolicy& akHandlePolicy,
	IVirtualMachine& arVM)
{
	uint32_t typeID = 0;
	ScriptTypeInfoRef type(a_object.ptr->type);
	if (arVM.GetScriptObjectType(type.ptr->name, typeID)) {
		uint64_t handle = akHandlePolicy.GetHandleForObject(0, akCObj);
		if (akHandlePolicy.HandleIsType(typeID, handle) || handle == akHandlePolicy.EmptyHandle()) {
			arVM.GetObjectBindPolicy()->BSScript_ObjectBindPolicy_BindObject(a_object, handle);
		}
	}
	type.Release();
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils

// @f4 0x14135d750  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* akCObj, BSScript::IObjectHandlePolicy* akHandlePolicy,
                              BSScript::IVirtualMachine* arVM)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (arVM->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = akHandlePolicy->GetHandleForObject(0x6b, akCObj);
        if (akHandlePolicy->HandleIsType(typeId, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils

// @f4 0x14135d820  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils {
class Target
{
public:
    void BSScript_ObjectBindPolicy_BindObject(void* self, uint64_t value);
};

class IObjectHandlePolicy
{
public:
    virtual void d0();
    virtual bool Check(uint32_t value, uint64_t pos);
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual uint64_t GetEnd();
    virtual uint64_t Seek(uint32_t count, uint64_t pos);
};

class IVirtualMachine
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual bool Lookup(void* key, uint32_t* out);
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual Target* GetTarget();
};

class ObjectTypeInfo
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t pad0c;
    char key[1];
};

struct Object
{
    uint64_t pad;
    ObjectTypeInfo* pType;
};

struct Holder
{
    Object* inner;

    void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(uint64_t pos, IObjectHandlePolicy* stream, IVirtualMachine* owner);
};

void Holder::BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(uint64_t akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* c = 0;
    uint32_t value = 0;
    if (inner->pType)
    {
        c = inner->pType;
        _InterlockedIncrement((long*)&c->uiRefCount);
    }
    if (arVM->Lookup(c->key, &value))
    {
        uint64_t p = akHandlePolicy->Seek(4, akCObj);
        if (akHandlePolicy->Check(value, p) || p == akHandlePolicy->GetEnd())
            arVM->GetTarget()->BSScript_ObjectBindPolicy_BindObject(this, p);
    }
    if (c && _InterlockedDecrement((long*)&c->uiRefCount) == 0)
        c->Destroy(1);
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils

// @f4 0x14135f4e0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils

// @f4 0x14135f660  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter {
void std_Func_class_Do_alloc_KeywordStoryEventArgConverter(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter(char* self, char* aFunc)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(aFunc);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((aFunc + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((aFunc + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((aFunc + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((aFunc + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((aFunc + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((aFunc + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((aFunc + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((aFunc + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc_KeywordStoryEventArgConverter(self, &out1, &out2);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter

// @f4 0x14135f710  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_KeywordStoryEventArgConverter(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_KeywordStoryEventArgConverter(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_KeywordStoryEventArgConverter

// @f4 0x14135f730  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2

// @f4 0x14135f8b0  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3(void* apThis)
{
	BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils(apThis);
	return apThis;
}

// @f4 0x14135f9b0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    uint8_t unknown010[0x8];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4(Object* object, const Source* aFunc)
{
    Source request;
    request.unknown000 = aFunc->unknown000;
    request.unknown004 = aFunc->unknown004;
    request.unknown008 = aFunc->unknown008;
    request.unknown00c = aFunc->unknown00c;
    request.unknown018 = aFunc->unknown018;
    request.unknown020 = aFunc->unknown020;
    request.unknown028 = aFunc->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4

// @f4 0x14135fa40  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3

// @f4 0x14135fa60  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
    int unknown020;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5(Object* object, const Source* aFunc)
{
    Source request;
    request.unknown000 = aFunc->unknown000;
    request.unknown004 = aFunc->unknown004;
    request.unknown008 = aFunc->unknown008;
    request.unknown010 = aFunc->unknown010;
    request.unknown018 = aFunc->unknown018;
    request.unknown020 = aFunc->unknown020;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5

// @f4 0x14135fae0  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4

// @f4 0x14135fb00  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6(void* apThis)
{
	BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4(apThis);
	return apThis;
}

// @f4 0x14135fc00  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_EmptyStoryEventArgConverter(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7(void* apThis)
{
	BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_EmptyStoryEventArgConverter(apThis);
	return apThis;
}

// @f4 0x14135fd00  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8(Object* object, const Source* aFunc)
{
    Source request;
    request.unknown000 = aFunc->unknown000;
    request.unknown004 = aFunc->unknown004;
    request.unknown008 = aFunc->unknown008;
    request.unknown00c = aFunc->unknown00c;
    request.unknown010 = aFunc->unknown010;
    request.unknown018 = aFunc->unknown018;
    request.unknown020 = aFunc->unknown020;
    request.unknown028 = aFunc->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8

// @f4 0x14135fda0  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7

// @f4 0x14135fdc0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9

// @f4 0x14135fe50  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8

// @f4 0x14135fe70  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10 {
extern "C" void std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10

// @f4 0x14135ff00  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9

// @f4 0x14135ff20  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* aFunc)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = aFunc->unk00;
    local.unk04 = aFunc->unk04;
    local.unk08 = aFunc->unk08;
    local.unk10 = aFunc->unk10;
    local.unk18 = aFunc->unk18;
    local.unk20 = aFunc->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11

// @f4 0x14135ffa0  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10

// @f4 0x14135ffc0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12

// @f4 0x141360050  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11

// @f4 0x141360070  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(Object* object, const Source* aFunc)
{
    Source request;
    request.unknown000 = aFunc->unknown000;
    request.unknown004 = aFunc->unknown004;
    request.unknown008 = aFunc->unknown008;
    request.unknown00c = aFunc->unknown00c;
    request.unknown010 = aFunc->unknown010;
    request.unknown018 = aFunc->unknown018;
    request.unknown020 = aFunc->unknown020;
    request.unknown028 = aFunc->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13

// @f4 0x141360110  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12

// @f4 0x141360130  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Object* object, const Source* aFunc)
{
    Source request;
    request.unknown000 = aFunc->unknown000;
    request.unknown004 = aFunc->unknown004;
    request.unknown008 = aFunc->unknown008;
    request.unknown00c = aFunc->unknown00c;
    request.unknown010 = aFunc->unknown010;
    request.unknown018 = aFunc->unknown018;
    request.unknown020 = aFunc->unknown020;
    request.unknown028 = aFunc->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14

// @f4 0x1413601d0  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13

// @f4 0x1413601f0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15

// @f4 0x141360280  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14

// @f4 0x1413602a0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16

// @f4 0x141360330  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15

// @f4 0x141360350  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17(void* apThis)
{
	BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter(apThis);
	return apThis;
}

// @f4 0x141360450  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_11[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_11), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18

// @f4 0x1413605d0  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19(void* apThis)
{
	BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter(apThis);
	return apThis;
}

// @f4 0x1413606d0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20(void* self, Src* aFunc)
{
    Tmp tmp;
    tmp.unk00 = aFunc->unk00;
    tmp.unk04 = aFunc->unk04;
    tmp.unk08 = aFunc->unk08;
    tmp.unk0c = aFunc->unk0c;
    tmp.unk18 = aFunc->unk18;
    tmp.unk20 = aFunc->unk20;
    tmp.unk28 = aFunc->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20

// @f4 0x141360760  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19

// @f4 0x141360780  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* aFunc)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = aFunc->unk00;
    local.unk04 = aFunc->unk04;
    local.unk08 = aFunc->unk08;
    local.unk10 = aFunc->unk10;
    local.unk18 = aFunc->unk18;
    local.unk20 = aFunc->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21

// @f4 0x141360800  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20

// @f4 0x141360820  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(void* apThis)
{
	BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(apThis);
	return apThis;
}

// @f4 0x141360920  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* aFunc)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = aFunc->unk00;
    local.unk04 = aFunc->unk04;
    local.unk08 = aFunc->unk08;
    local.unk10 = aFunc->unk10;
    local.unk18 = aFunc->unk18;
    local.unk20 = aFunc->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23

// @f4 0x1413609a0  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22

// @f4 0x1413609c0  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17();

void *BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24(void *object) {
  BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17();
  return object;
}

// @f4 0x141360ac0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_UIntStoryEventArgConverter_EmptyStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_UIntStoryEventArgConverter_EmptyStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25

// @f4 0x141360e20  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141360ed0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_KeywordStoryEventArgConverter {
void std_Func_class_Do_alloc_KeywordStoryEventArgConverter(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSCore_CreateThreadScrapFunction_KeywordStoryEventArgConverter(char* arg0, char* arFunctor)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arFunctor);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arFunctor + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arFunctor + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arFunctor + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arFunctor + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arFunctor + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arFunctor + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arFunctor + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arFunctor + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc_KeywordStoryEventArgConverter(arg0, &out1, &out2);
    return arg0;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_KeywordStoryEventArgConverter

// @f4 0x141360f40  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
// BSCore::CreateThreadScrapFunction<StoryEventArguments>  // src: PDB 1.10.155

extern const unsigned char std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* buffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

struct StoryEventArguments
{
    unsigned int uiVarIndex;      // 0x00
    unsigned char pad0[0x0C];     // 0x04
    const void* TheEvent;         // 0x10
    void* rVM;                    // 0x18
    unsigned int uiArgCount;      // 0x20
    unsigned char pad1[0x0C];     // 0x24
};

struct ScrapFunctionImpl
{
    const void* vftable;          // 0x00
    unsigned int uiVarIndex;      // 0x08
    unsigned char pad0[0x0C];     // 0x0C
    const void* TheEvent;         // 0x18
    void* rVM;                    // 0x20
    unsigned int uiArgCount;      // 0x28
    unsigned char pad1[0x0C];     // 0x2C
};

struct ThreadScrapFunction
{
    unsigned char pad0[0x18];     // 0x00
    ScrapFunctionImpl* impl;      // 0x18
};

ThreadScrapFunction* BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(ThreadScrapFunction* result, StoryEventArguments* arFunctor)
{
    Guard guard;
    guard.state = 0;

    unsigned int uiVarIndex = arFunctor->uiVarIndex;
    const void* TheEvent = arFunctor->TheEvent;
    void* rVM = arFunctor->rVM;
    unsigned int uiArgCount = arFunctor->uiArgCount;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    ScrapFunctionImpl* impl = (ScrapFunctionImpl*)ScrapHeap_Allocate(heap, 0x38, 8);
    if (impl != nullptr)
    {
        const void** vt = &impl->vftable;
        *vt = std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter;
        impl->uiVarIndex = uiVarIndex;
        impl->TheEvent = TheEvent;
        impl->rVM = rVM;
        impl->uiArgCount = uiArgCount;
        result->impl = impl;
    }
    else
    {
        result->impl = nullptr;
    }
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141360ff0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils

// @f4 0x1413610b0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(void* self, Src* arFunctor)
{
    Tmp tmp;
    tmp.unk00 = arFunctor->unk00;
    tmp.unk04 = arFunctor->unk04;
    tmp.unk08 = arFunctor->unk08;
    tmp.unk0c = arFunctor->unk0c;
    tmp.unk18 = arFunctor->unk18;
    tmp.unk20 = arFunctor->unk20;
    tmp.unk28 = arFunctor->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_2

// @f4 0x141361110  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* arFunctor)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = arFunctor->unk00;
    local.unk04 = arFunctor->unk04;
    local.unk08 = arFunctor->unk08;
    local.unk10 = arFunctor->unk10;
    local.unk18 = arFunctor->unk18;
    local.unk20 = arFunctor->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3

// @f4 0x141361160  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4

// @f4 0x141361220  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_5 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_5

// @f4 0x1413612e0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_5(Object* object, const Source* arFunctor)
{
    Source request;
    request.unknown000 = arFunctor->unknown000;
    request.unknown004 = arFunctor->unknown004;
    request.unknown008 = arFunctor->unknown008;
    request.unknown00c = arFunctor->unknown00c;
    request.unknown010 = arFunctor->unknown010;
    request.unknown018 = arFunctor->unknown018;
    request.unknown020 = arFunctor->unknown020;
    request.unknown028 = arFunctor->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6

// @f4 0x141361340  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_6(void* self, Src* arFunctor)
{
    Tmp tmp;
    tmp.unk00 = arFunctor->unk00;
    tmp.unk04 = arFunctor->unk04;
    tmp.unk08 = arFunctor->unk08;
    tmp.unk0c = arFunctor->unk0c;
    tmp.unk18 = arFunctor->unk18;
    tmp.unk20 = arFunctor->unk20;
    tmp.unk28 = arFunctor->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7

// @f4 0x1413613a0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
struct ReferenceArgument
{
    uint32_t handle;
    uint32_t formId;

    ReferenceArgument(const ReferenceArgument& source)
        : handle(source.handle), formId(source.formId) {}

};
struct EmptyArgument {};
struct Location;
struct ScriptObject;

struct StoryEventArguments
{
    ReferenceArgument subject;
    ReferenceArgument target;
    EmptyArgument placeholder;
    const Location* location;
    const ScriptObject* context;
    uint32_t condition;

    StoryEventArguments(const StoryEventArguments& source)
        : subject(source.subject), target(source.target), location(source.location),
          context(source.context), condition(source.condition)
    {
    }
};

struct StoryArgumentFunction;
struct ScrapAllocator {};

void std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(StoryArgumentFunction* function, StoryEventArguments arguments,
                   const ScrapAllocator& allocator);

StoryArgumentFunction* BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_BoolStoryEventArgConverter(StoryArgumentFunction* function,
                                    const StoryEventArguments& arFunctor)
{
    ScrapAllocator allocator;
    std_Func_class_Do_alloc_LocationStoryEventArgConverter_BoolStoryEventArgConverter(function, arFunctor, allocator);
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x141361400  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_7(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* arFunctor)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = arFunctor->unk00;
    local.unk04 = arFunctor->unk04;
    local.unk08 = arFunctor->unk08;
    local.unk10 = arFunctor->unk10;
    local.unk18 = arFunctor->unk18;
    local.unk20 = arFunctor->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8

// @f4 0x141361450  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_8(void* self, Src* arFunctor)
{
    Tmp tmp;
    tmp.unk00 = arFunctor->unk00;
    tmp.unk04 = arFunctor->unk04;
    tmp.unk08 = arFunctor->unk08;
    tmp.unk0c = arFunctor->unk0c;
    tmp.unk18 = arFunctor->unk18;
    tmp.unk20 = arFunctor->unk20;
    tmp.unk28 = arFunctor->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9

// @f4 0x1413614b0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_9(Object* object, const Source* arFunctor)
{
    Source request;
    request.unknown000 = arFunctor->unknown000;
    request.unknown004 = arFunctor->unknown004;
    request.unknown008 = arFunctor->unknown008;
    request.unknown00c = arFunctor->unknown00c;
    request.unknown010 = arFunctor->unknown010;
    request.unknown018 = arFunctor->unknown018;
    request.unknown020 = arFunctor->unknown020;
    request.unknown028 = arFunctor->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10

// @f4 0x141361510  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_10(Object* object, const Source* arFunctor)
{
    Source request;
    request.unknown000 = arFunctor->unknown000;
    request.unknown004 = arFunctor->unknown004;
    request.unknown008 = arFunctor->unknown008;
    request.unknown00c = arFunctor->unknown00c;
    request.unknown010 = arFunctor->unknown010;
    request.unknown018 = arFunctor->unknown018;
    request.unknown020 = arFunctor->unknown020;
    request.unknown028 = arFunctor->unknown028;

    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11

// @f4 0x141361570  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12 {
struct Params
{
    Params(const Params& other)
    {
        a = other.a;
        b = other.b;
        c = other.c;
        d = other.d;
        e = other.e;
        f = other.f;
        g = other.g;
    }

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
    uint32_t c;     // 0x08
    uint32_t d;     // 0x0c
    char pad10[8];
    uint64_t e;     // 0x18
    uint64_t f;     // 0x20
    uint32_t g;     // 0x28
};

struct Result
{
    void* value;
};

struct Target;

Target* std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(Target* self, Params params, Result* result);

Target* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(Target* self, Params arFunctor)
{
    Result result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(self, arFunctor, &result);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12

// @f4 0x1413615d0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(void* self, Src* arFunctor)
{
    Tmp tmp;
    tmp.unk00 = arFunctor->unk00;
    tmp.unk04 = arFunctor->unk04;
    tmp.unk08 = arFunctor->unk08;
    tmp.unk0c = arFunctor->unk0c;
    tmp.unk18 = arFunctor->unk18;
    tmp.unk20 = arFunctor->unk20;
    tmp.unk28 = arFunctor->unk28;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13

// @f4 0x141361630  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_RefStoryEventArgConverter_BoolStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_RefStoryEventArgConverter_BoolStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x1413616f0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_14 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_11[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_11), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_14

// @f4 0x1413617a0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_RefStoryEventArgConverter_FormStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_RefStoryEventArgConverter_FormStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x141361860  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15 {
// Request settings; the field at 0x10 is not carried over when copied.
struct Settings
{
    Settings(const Settings& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }

    uint32_t unk00; // 0x00
    uint32_t unk04; // 0x04
    uint32_t unk08; // 0x08
    uint32_t unk0C; // 0x0C
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint32_t unk28; // 0x28
};

struct Object
{
    Object* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(const Settings& settings);
    void              std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(Settings* settings, uint32_t* result); // applies a copy of the settings
};

// Applies a copy of the settings and returns this.
Object* Object::BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_13(const Settings& arFunctor)
{
    Settings copy(arFunctor);
    uint32_t result;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(&copy, &result);
    return this;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15

// @f4 0x1413618c0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_14(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* arFunctor)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = arFunctor->unk00;
    local.unk04 = arFunctor->unk04;
    local.unk08 = arFunctor->unk08;
    local.unk10 = arFunctor->unk10;
    local.unk18 = arFunctor->unk18;
    local.unk20 = arFunctor->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16

// @f4 0x141361910  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_19[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_19), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17

// @f4 0x1413619d0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18 {
extern "C" void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src* arFunctor)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11_Src local;
    local.unk00 = arFunctor->unk00;
    local.unk04 = arFunctor->unk04;
    local.unk08 = arFunctor->unk08;
    local.unk10 = arFunctor->unk10;
    local.unk18 = arFunctor->unk18;
    local.unk20 = arFunctor->unk20;
    std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_18

// @f4 0x141361a20  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_19 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_12[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_12), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_19

// @f4 0x141361ae0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_UIntStoryEventArgConverter_EmptyStoryEventArgConverter[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_UIntStoryEventArgConverter_EmptyStoryEventArgConverter), callable(source) {}
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141361b90  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SuspendedScript {
class BSStorage;

namespace GameScript {
class SuspendedScript {
public:
    bool Save(BSStorage& arStorage) const;
    unsigned char pad00[0x10];
};
}

struct SaveSuspendedScriptArrayFunctor {
    int operator()(const GameScript::SuspendedScript& arScript)
    {
        bOK = bOK && arScript.Save(*pStorage);
        return bOK ? 1 : 0;
    }
    bool bOK;
    BSStorage* pStorage;
};

struct ScriptArray {
    GameScript::SuspendedScript* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x141361b90
int BSTArray_ForEach_SuspendedScript(ScriptArray* apArray, SaveSuspendedScriptArrayFunctor* functor)
{
    GameScript::SuspendedScript* pIter = !apArray->uiSize ? 0 : apArray->pData;
    GameScript::SuspendedScript* pEnd = !apArray->uiSize ? 0 : apArray->pData + apArray->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        iResult = (*functor)(*pIter);
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace ns_BSTArray_ForEach_SuspendedScript

// @f4 0x141361c30  game/script/BGSGameScriptUtils.cpp:322
namespace ns_GameScript_LogObjectError_lambda_669174e3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_669174e3(void* aNameFunctor, void* apError, ErrorHandler* arVM, uint32_t aStackID, uint32_t aSeverity)
{
    LambdaCapture capture;
    capture.arg0 = aNameFunctor;
    capture.arg1 = apError;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)arVM;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(arVM, &message, aStackID, aSeverity);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_669174e3

// @f4 0x141361cb0  game/script/BGSGameScriptUtils.cpp:322
namespace ns_GameScript_LogObjectError_lambda_a1c4875e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_a1c4875e(void* aNameFunctor, void* apError, ErrorHandler* arVM, uint32_t aStackID, uint32_t aSeverity)
{
    LambdaCapture capture;
    capture.arg0 = aNameFunctor;
    capture.arg1 = apError;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)arVM;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(arVM, &message, aStackID, aSeverity);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_a1c4875e

// @f4 0x141361d30  game/script/BGSGameScriptUtils.cpp:322
namespace ns_GameScript_LogObjectError_lambda_c5ed8583 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_c5ed8583(void* aNameFunctor, void* apError, ErrorHandler* arVM, uint32_t aStackID, uint32_t aSeverity)
{
    LambdaCapture capture;
    capture.arg0 = aNameFunctor;
    capture.arg1 = apError;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)arVM;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(arVM, &message, aStackID, aSeverity);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_c5ed8583

// @f4 0x141361db0  game/script/BGSGameScriptUtils.cpp:322
namespace ns_GameScript_LogObjectError_lambda_c64b4243 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_c64b4243(void* aNameFunctor, void* apError, ErrorHandler* arVM, uint32_t aStackID, uint32_t aSeverity)
{
    LambdaCapture capture;
    capture.arg0 = aNameFunctor;
    capture.arg1 = apError;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)arVM;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(arVM, &message, aStackID, aSeverity);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_c64b4243

// @f4 0x141361fe0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_336031de {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_336031de

// @f4 0x141362060  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_3f05b228 {

struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_3f05b228

// @f4 0x141362200  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b3124df4 {

struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b3124df4

// @f4 0x141362280  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a {
struct ErrorContext;
struct IVirtualMachine;


struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct IVirtualMachine
{
    typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t, uint32_t);
    static const size_t reportErrorSlot = 60;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a(const ErrorContext* context, uint32_t severity, uint32_t stackId);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a(const ErrorContext* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.context = aFunctorOrString;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    BSFixedString_ctor(&message.cachedText);
    dispatch[reportErrorSlot](this, &message, aStackID, aSeverity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a

// @f4 0x141364bf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor

// @f4 0x141364c30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor

// @f4 0x141364c70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor

// @f4 0x141364cb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor

// @f4 0x141364cf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor

// @f4 0x141364d30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor

// @f4 0x141364d70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor

// @f4 0x141364e00  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
struct IndexTable;

IndexTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(IndexTable* table, uint32_t index, int value);


struct Result
{
    int value;
    uint32_t unk04;
    uint64_t unk08;
    BGSStoryEvent* source;
    void* context;
    uint32_t valid;
};

Result* GameScript_StoryEventArguments_ctor_FormStoryEventArgConverter(Result* out, BGSStoryEvent* aEvent, void* arVM, const int8_t* asArg1Name)
{
    uint32_t index = aEvent->uiIndex;
    int key = (asArg1Name[1] << 8) + asArg1Name[0];
    int& slot = out->value;
    slot = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), index, key);
    out->source = aEvent;
    out->context = arVM;
    out->valid = 1;
    return out;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141364f00  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_KeywordStoryEventArgConverter {

namespace BSScript
{
class IVirtualMachine;
}



namespace GameScript
{
namespace
{
// src: reasoned from the two-character member ID and event index lookup
inline unsigned int FindStoryEventMemberIndex(unsigned int eventIndex, const char* name)
{
    return BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(
        eventIndex, name[1] * 256 + name[0]);
}

// src: reasoned from the shared member-index state of the argument converters
class StoryEventArgConverter
{
public:
    StoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : memberIndex(FindStoryEventMemberIndex(event.uiIndex, name))
    {
    }

private:
    unsigned int memberIndex;
};

// src: PC_PDB_2019 0x141364f00
class KeywordStoryEventArgConverter : public StoryEventArgConverter
{
public:
    KeywordStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class LocationStoryEventArgConverter : public StoryEventArgConverter
{
public:
    LocationStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class RefStoryEventArgConverter : public StoryEventArgConverter
{
public:
    RefStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class UIntStoryEventArgConverter : public StoryEventArgConverter
{
public:
    UIntStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

// src: PC_PDB_2019 0x141364f00
template <class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6>
class StoryEventArguments
{
public:
    StoryEventArguments(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM,
                        const char* asArg1Name, const char* asArg2Name, const char* asArg3Name,
                        const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

private:
    // src: reasoned from the six member lookups and the saved event and VM
    Arg1 arg1;
    Arg2 arg2;
    Arg3 arg3;
    Arg4 arg4;
    Arg5 arg5;
    Arg6 arg6;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    unsigned int argCount;
};

template <>
StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter,
                    RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                    UIntStoryEventArgConverter>::StoryEventArguments(
    const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name,
    const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name,
    const char* asArg6Name)
    : arg1(aEvent, asArg1Name),
      arg2(aEvent, asArg2Name),
      arg3(aEvent, asArg3Name),
      arg4(aEvent, asArg4Name),
      arg5(aEvent, asArg5Name),
      arg6(aEvent, asArg6Name),
      event(aEvent), vm(arVM), argCount(6)
{
}
}
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_KeywordStoryEventArgConverter

// @f4 0x141365090  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
struct Object;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};


struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, BGSStoryEvent*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BGSGameScriptUtils(Object3* __restrict aEvent, BGSStoryEvent* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->uiIndex;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141365170  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_BGSGameScriptUtils {
struct Context
{
    uint32_t field_00;
    uint32_t field_04;
};

extern void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern uint32_t BGSStoryEventManager_GetEventMemberIndex(void* source, uint32_t seed, int value);

struct Entry
{
    uint32_t id;

    Entry(Context* context, const char* bytes)
    {
        uint32_t seed = context->field_04;
        int value = (bytes[1] << 8) + bytes[0];
        id = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), seed, value);
    }
};

struct Result
{
    Entry first;
    Entry second;
    uint64_t field_08;
    Context* context;
    void* extra;
    uint32_t kind;

    Result(Context* inContext, void* inExtra, const char* low, const char* high);
};

// Builds a result record from two 16-bit little-endian values read from signed bytes.
Result::Result(Context* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
    : first(aEvent, asArg1Name),
      second(aEvent, asArg2Name),
      context(aEvent),
      extra(arVM),
      kind(2)
{
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_BGSGameScriptUtils

// @f4 0x141365280  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter {

struct ChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};

ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable* table, uint32_t id, int32_t tag);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter

// @f4 0x1413653e0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_RefStoryEventArgConverter(Cls* self, void* aEvent, void* arVM, uint8_t* asArg1Name, uint8_t* asArg2Name, uint8_t* asArg3Name)
{
    int ebx = (int)(int8_t)asArg1Name[1];
    int eax = (int)(int8_t)asArg1Name[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (int)(int8_t)asArg2Name[1];
    eax = (int)(int8_t)asArg2Name[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (int)(int8_t)asArg3Name[1];
    eax = (int)(int8_t)asArg3Name[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = aEvent;
    self->p18 = arVM;
    self->i20 = 3;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils

// @f4 0x141365510  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
{
    first = Resolve(aEvent, asArg1Name);
    second = Resolve(aEvent, asArg2Name);
    origin.Set(aEvent, arVM);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2

// @f4 0x141365620  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3 {
struct ChannelTable;

struct BytePair
{
    int8_t low;
    int8_t high;
};


struct Result
{
    int32_t first;
    int32_t second;
    uint64_t unk08;
    BGSStoryEvent* source;
    void* extra;
    int32_t count;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*, uint32_t, int32_t);

static inline int ReadPair(const BytePair* pair)
{
    const int high = pair->high;
    const int low = pair->low;
    return (high << 8) + low;
}

Result* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BGSGameScriptUtils(Result* result, BGSStoryEvent* aEvent, void* arVM, const BytePair* asArg1Name, const BytePair* asArg2Name)
{
    uint32_t code = aEvent->uiIndex;
    const int firstValue = ReadPair(asArg1Name);
    result->first = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable*>(reinterpret_cast<void*>(BSTSingletonImplicit_BGSStoryEventManager_QInstance())), code, firstValue);

    code = aEvent->uiIndex;
    const int secondValue = (asArg2Name->high << 8) + asArg2Name->low;
    (&result->second)[0] = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable*>(reinterpret_cast<void*>(BSTSingletonImplicit_BGSStoryEventManager_QInstance())), code, secondValue);

    result->source = aEvent;
    result->extra = arVM;
    result->count = 2;
    return result;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3

// @f4 0x141365750  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);


struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    BGSStoryEvent* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils(Dst* self, BGSStoryEvent* aEvent, void* arVM, int8_t* asArg1Name, int8_t* asArg2Name, int8_t* asArg3Name, int8_t* asArg4Name, int8_t* asArg5Name)
{
    uint32_t v = aEvent->uiIndex;

    int b0 = asArg1Name[1];
    int b1 = asArg1Name[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = aEvent->uiIndex;
    int c0 = asArg2Name[1];
    int c1 = asArg2Name[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = aEvent->uiIndex;
    int d0 = asArg3Name[1];
    int d1 = asArg3Name[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = aEvent->uiIndex;
    int e0 = asArg4Name[1];
    int e1 = asArg4Name[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = aEvent->uiIndex;
    int f0 = asArg5Name[1];
    int f1 = asArg5Name[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = aEvent;
    self->unk20 = arVM;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4

// @f4 0x1413658d0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5 {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5

// @f4 0x141365a30  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BoolStoryEventArgConverter(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x141365b90  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6 {



namespace BSScript {
	class IVirtualMachine;
}

// Converts one story event member (named by a two-character code) to a script argument.
struct StoryEventArgConverter {
	StoryEventArgConverter(const BGSStoryEvent& aEvent, const char* asName)
	{
		unsigned int uiEventIndex = aEvent.uiIndex;
		unsigned int uiName = (asName[1] << 8) + asName[0];
		uiMemberIndex = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(uiEventIndex, uiName);
	}
	unsigned int uiMemberIndex;
};

// GameScript::`anonymous namespace'::StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
class GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3_ {
public:
	GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3_(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

	StoryEventArgConverter Arg1;
	StoryEventArgConverter Arg2;
	StoryEventArgConverter Arg3;
	const BGSStoryEvent* pEvent;
	BSScript::IVirtualMachine* pVM;
	unsigned int uiArgCount;
};

// src: PC_PDB_2019 0x141365b90
GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3_::GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3_(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name)
	: Arg1(aEvent, asArg1Name), Arg2(aEvent, asArg2Name), Arg3(aEvent, asArg3Name), pEvent(&aEvent), pVM(&arVM), uiArgCount(3)
{
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6

// @f4 0x141365cc0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7 {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7

// @f4 0x141365e40  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);


struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    BGSStoryEvent* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5(Dst* self, BGSStoryEvent* aEvent, void* arVM, int8_t* asArg1Name, int8_t* asArg2Name, int8_t* asArg3Name, int8_t* asArg4Name, int8_t* asArg5Name)
{
    uint32_t v = aEvent->uiIndex;

    int b0 = asArg1Name[1];
    int b1 = asArg1Name[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = aEvent->uiIndex;
    int c0 = asArg2Name[1];
    int c1 = asArg2Name[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = aEvent->uiIndex;
    int d0 = asArg3Name[1];
    int d1 = asArg3Name[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = aEvent->uiIndex;
    int e0 = asArg4Name[1];
    int e1 = asArg4Name[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = aEvent->uiIndex;
    int f0 = asArg5Name[1];
    int f1 = asArg5Name[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = aEvent;
    self->unk20 = arVM;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8

// @f4 0x141365fe0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);


struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    BGSStoryEvent* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6(Dst* self, BGSStoryEvent* aEvent, void* arVM, int8_t* asArg1Name, int8_t* asArg2Name, int8_t* asArg3Name, int8_t* asArg4Name, int8_t* asArg5Name)
{
    uint32_t v = aEvent->uiIndex;

    int b0 = asArg1Name[1];
    int b1 = asArg1Name[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = aEvent->uiIndex;
    int c0 = asArg2Name[1];
    int c1 = asArg2Name[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = aEvent->uiIndex;
    int d0 = asArg3Name[1];
    int d1 = asArg3Name[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = aEvent->uiIndex;
    int e0 = asArg4Name[1];
    int e1 = asArg4Name[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = aEvent->uiIndex;
    int f0 = asArg5Name[1];
    int f1 = asArg5Name[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = aEvent;
    self->unk20 = arVM;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9

// @f4 0x141366160  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10 {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10

// @f4 0x1413662c0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11 {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11

// @f4 0x141366420  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BoolStoryEventArgConverter {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
{
    first = Resolve(aEvent, asArg1Name);
    second = Resolve(aEvent, asArg2Name);
    origin.Set(aEvent, arVM);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x141366510  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12 {
struct Object;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};


struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, BGSStoryEvent*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BGSGameScriptUtils_2(Object3* __restrict aEvent, BGSStoryEvent* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->uiIndex;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12

// @f4 0x1413665f0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
{
    first = Resolve(aEvent, asArg1Name);
    second = Resolve(aEvent, asArg2Name);
    origin.Set(aEvent, arVM);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x141366700  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter {
struct ChannelTable;


struct LocalChannelTable;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(BGSStoryEvent* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        BGSStoryEvent* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter(ChannelSet* self, BGSStoryEvent* aEvent,
                                    ChannelOwner* arVM, const char* asArg1Name, const char* asArg2Name,
                                    const char* asArg3Name, const char* asArg4Name)
{
    self->channels[0] = ResolveChannel(aEvent->uiIndex, asArg1Name);
    self->channels[1] = ResolveChannel(aEvent->uiIndex, asArg2Name);
    self->channels[2] = ResolveChannel(aEvent->uiIndex, asArg3Name);
    self->channels[3] = ResolveChannel(aEvent->uiIndex, asArg4Name);
    self->binding.Set(aEvent, arVM, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter

// @f4 0x141366860  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_13 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9(Cls* self, void* aEvent, void* arVM, uint8_t* asArg1Name, uint8_t* asArg2Name, uint8_t* asArg3Name)
{
    int ebx = (int)(int8_t)asArg1Name[1];
    int eax = (int)(int8_t)asArg1Name[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (int)(int8_t)asArg2Name[1];
    eax = (int)(int8_t)asArg2Name[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(aEvent) + 4);
    ebx = (int)(int8_t)asArg3Name[1];
    eax = (int)(int8_t)asArg3Name[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = aEvent;
    self->p18 = arVM;
    self->i20 = 3;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_13

// @f4 0x141366990  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
{
    first = Resolve(aEvent, asArg1Name);
    second = Resolve(aEvent, asArg2Name);
    origin.Set(aEvent, arVM);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14

// @f4 0x141366aa0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15 {

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BGSStoryEvent* source;
    void* unk18;
    uint32_t unk20;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(void* context, uint32_t index, int value);

static inline int Lookup(const uint8_t* pair, uint32_t index)
{
    int value = (int8_t)pair[1];
    value <<= 8;
    value += (int8_t)pair[0];
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), index, value);
}

// src: PC_PDB_2019 0x141366aa0
Result* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(Result* result, BGSStoryEvent* aEvent, void* arVM, const uint8_t* asArg1Name, const uint8_t* asArg2Name, const uint8_t* asArg3Name)
{
    result->unk00 = Lookup(asArg1Name, aEvent->uiIndex);
    result->unk04 = Lookup(asArg2Name, aEvent->uiIndex);
    (&result->unk08)[0] = Lookup(asArg3Name, aEvent->uiIndex);
    result->source = aEvent;
    result->unk18 = arVM;
    result->unk20 = 3;
    return result;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15

// @f4 0x141366bd0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* aEvent, void* arVM, const char* asArg1Name, const char* asArg2Name)
{
    first = Resolve(aEvent, asArg1Name);
    second = Resolve(aEvent, asArg2Name);
    origin.Set(aEvent, arVM);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16

// @f4 0x141366cc0  game/script/BGSGameScriptUtils.cpp:231
namespace ns_GameScript_StoryEventArguments_ctor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
struct Object;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};


struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, BGSStoryEvent*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_UIntStoryEventArgConverter(Object3* __restrict aEvent, BGSStoryEvent* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->uiIndex;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141367710  game/script/BGSGameScriptUtils.cpp:193
namespace ns_GameScript_BoolStoryEventArgConverter_ctor {
struct BoolStoryEventArgConverter
{
    uint32_t uiVarIndex;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(BoolStoryEventArgConverter* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

BoolStoryEventArgConverter* GameScript_BoolStoryEventArgConverter_ctor(BoolStoryEventArgConverter* result, uint32_t auiEventIndex, const Source* asArgName)
{
    int32_t combined = (asArgName->unknown001 << 8) + asArgName->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, auiEventIndex, asArgName);
    result->uiVarIndex = BGSStoryEventManager_GetEventMemberIndex(object, auiEventIndex, combined);
    return result;
}
}   // namespace ns_GameScript_BoolStoryEventArgConverter_ctor

// @f4 0x141367790  game/script/BGSGameScriptUtils.cpp:129
namespace ns_GameScript_FormStoryEventArgConverter_ctor {
struct FormStoryEventArgConverter
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(FormStoryEventArgConverter* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

FormStoryEventArgConverter* GameScript_FormStoryEventArgConverter_ctor(FormStoryEventArgConverter* result, uint32_t auiEventIndex, const Source* asArgName)
{
    int32_t combined = (asArgName->unknown001 << 8) + asArgName->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, auiEventIndex, asArgName);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, auiEventIndex, combined);
    return result;
}
}   // namespace ns_GameScript_FormStoryEventArgConverter_ctor

// @f4 0x1413677f0  game/script/BGSGameScriptUtils.cpp:161
namespace ns_GameScript_KeywordStoryEventArgConverter_ctor {
struct KeywordStoryEventArgConverter
{
    uint32_t uiVarIndex;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(KeywordStoryEventArgConverter* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

KeywordStoryEventArgConverter* GameScript_KeywordStoryEventArgConverter_ctor(KeywordStoryEventArgConverter* result, uint32_t auiEventIndex, const Source* asArgName)
{
    int32_t combined = (asArgName->unknown001 << 8) + asArgName->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, auiEventIndex, asArgName);
    result->uiVarIndex = BGSStoryEventManager_GetEventMemberIndex(object, auiEventIndex, combined);
    return result;
}
}   // namespace ns_GameScript_KeywordStoryEventArgConverter_ctor

// @f4 0x141367850  game/script/BGSGameScriptUtils.cpp:145
namespace ns_GameScript_LocationStoryEventArgConverter_ctor {
struct LookupTable;

LookupTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(LookupTable* table, uint32_t category, int32_t key);

struct LocationStoryEventArgConverter
{
    int32_t index;
};

LocationStoryEventArgConverter* GameScript_LocationStoryEventArgConverter_ctor(LocationStoryEventArgConverter* result, uint32_t auiEventIndex, const int8_t* asArgName)
{
    int32_t key = asArgName[1] * 256 + asArgName[0];
    LookupTable* table = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    result->index = BGSStoryEventManager_GetEventMemberIndex(table, auiEventIndex, key);
    return result;
}
}   // namespace ns_GameScript_LocationStoryEventArgConverter_ctor

// @f4 0x1413678b0  game/script/BGSGameScriptUtils.cpp:113
namespace ns_GameScript_RefStoryEventArgConverter_ctor {
struct RefStoryEventArgConverter
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(RefStoryEventArgConverter* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

RefStoryEventArgConverter* GameScript_RefStoryEventArgConverter_ctor(RefStoryEventArgConverter* result, uint32_t auiEventIndex, const Source* asArgName)
{
    int32_t combined = (asArgName->unknown001 << 8) + asArgName->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, auiEventIndex, asArgName);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, auiEventIndex, combined);
    return result;
}
}   // namespace ns_GameScript_RefStoryEventArgConverter_ctor

// @f4 0x141367920  game/script/BGSGameScriptUtils.cpp:94
namespace ns_GameScript_StoryEventArgConverterBase_ctor {
struct StoryEventArgConverterBase
{
    uint32_t uiVarIndex;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(StoryEventArgConverterBase* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

StoryEventArgConverterBase* GameScript_StoryEventArgConverterBase_ctor(StoryEventArgConverterBase* result, uint32_t auiEventIndex, const Source* asArgName)
{
    int32_t combined = (asArgName->unknown001 << 8) + asArgName->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, auiEventIndex, asArgName);
    result->uiVarIndex = BGSStoryEventManager_GetEventMemberIndex(object, auiEventIndex, combined);
    return result;
}
}   // namespace ns_GameScript_StoryEventArgConverterBase_ctor

// @f4 0x141367990  game/script/BGSGameScriptUtils.cpp:177
namespace ns_GameScript_UIntStoryEventArgConverter_ctor {
struct Table;

struct Handle {
    Handle(uint32_t handleValue) : value(handleValue) {}

    uint32_t value;
};

Table* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_GetEventMemberIndex(Table* table, uint32_t id, int32_t code);

// Looks up the entry for an id and a two-letter code.
Handle GameScript_UIntStoryEventArgConverter_ctor(uint32_t auiEventIndex, const char* asArgName)
{
    int32_t packed = (asArgName[1] << 8) + asArgName[0];
    return Handle(BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), auiEventIndex, packed));
}
}   // namespace ns_GameScript_UIntStoryEventArgConverter_ctor

// @f4 0x141367bd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor

// @f4 0x141367bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor

// @f4 0x141367c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor

// @f4 0x141367c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor

// @f4 0x141367c50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor

// @f4 0x141367c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor

// @f4 0x141367c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor

// @f4 0x141368d40  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5 {
struct Object3
{
    uint8_t pad0[0x8];
    struct Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0xf];
    unsigned char m30;
    uint8_t pad31[0xf];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
};

extern __declspec(thread) int etMemContextS;

struct TlsGuard
{
    int saved;
    TlsGuard(int val)
    {
        saved = etMemContextS;
        etMemContextS = val;
    }
    ~TlsGuard()
    {
        etMemContextS = saved;
    }
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern void* BSScript_Variable_QNoneValue_noneVar;
extern void* noneVar_uiValue;
extern unsigned char atexit_BSScript_Variable_QNoneValue_noneVar[];
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void*, uint32_t) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(void*, void*, void*, void*) throw();
void BSScript_Variable_Assign(void*, void*) throw();
int atexit(void (__cdecl*)(void)) throw();

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char m4;
    uint8_t pad5[0xb];
    void* m10;
    void* m18;
    unsigned int m20;

    bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(Object3* arArgs);
};

bool Object2::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(Object3* arArgs)
{
    TlsGuard guard(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, m20);
    GameScript_RefStoryEventArgConverter_ConvertVariable(this, m10, m18, arArgs->m8);
    if (m20 > 1)
    {
        GameScript_RefStoryEventArgConverter_ConvertVariable(&m4, m10, m18, (uint8_t*)arArgs->m8 + 0x10);
    }
    if (m20 > 2)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m20, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 3)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m30, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 4)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m40, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 5)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m50, &BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5

// @f4 0x141368f20  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6 {
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    BGSKeyword* QKeyword(uint32_t index) const throw();
};


template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar();

extern __declspec(thread) uint32_t etMemContextS;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(
            event.QKeyword(index), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        out.Assign(BSScript_Variable_QNoneValue_noneVar);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x141368f20
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6

// @f4 0x1413690b0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7 {
// src: PC_PDB_2019 0x1413690b0

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
Form* BGSStoryEvent_QForm(StoryEvent* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(Variable* output, Form* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(Invocation* invocation, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arArgs->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arArgs->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        Form* form = BGSStoryEvent_QForm(event, index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arArgs->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7

// @f4 0x141369270  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8 {
// src: PC_PDB_2019 0x141369270

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
Form* BGSStoryEvent_QLocation(StoryEvent* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(Variable* output, Form* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(Invocation* invocation, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arArgs->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arArgs->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        Form* form = BGSStoryEvent_QLocation(event, index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arArgs->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8

// @f4 0x141369620  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10 {
// src: PC_PDB_2019 0x141369620

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(void* output, void* form, void* context);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(Invocation* invocation, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arArgs->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arArgs->data + 1);

    Variable temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10

// @f4 0x141369810  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11 {
// src: PC_PDB_2019 0x141369810

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(void* output, void* form, void* context);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, void* event, void* context, void* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(Invocation* invocation, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arArgs->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arArgs->data + 1);

    Variable temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk10, invocation->event, invocation->context, arArgs->data + 4);

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11

// @f4 0x1413699d0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12 {
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    TESForm* QForm(uint32_t index) const throw();
};


template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar_address();

extern __declspec(thread) uint32_t etMemContextS;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(
            event.QForm(index), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
        }
        out.Assign(BSScript_Variable_QNoneValue_noneVar);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x1413699d0
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12

// @f4 0x141369b60  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};


struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    BGSStoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable* variable);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(Variable* output, TESForm* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

// Serializes the story-event arguments into the script VM argument array.
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(Invocation* invocation, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arArgs->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arArgs->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        BGSStoryEvent* event = invocation->event;
        Variable* data = arArgs->data;
        void* context = invocation->context;

        TESForm* form = event->QForm(index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct TypeWord { uint64_t value; };
        TypeWord fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.value;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arArgs->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arArgs->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13

// @f4 0x141369ea0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_BoolStoryEventArgConverter {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}


template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~StoryEventMemoryContext() { etMemContextS = previous; }

private:
    int previous;
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_BoolStoryEventArgConverter_ConvertVariable(const bool*, void*, void*, BSScript::Variable*) throw();

struct RefBoolStoryEventArguments
{
    uint32_t reference;
    bool boolean;
    uint8_t unusedConverters[11];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141369ea0 (ref/bool specialization of StoryEventArguments::operator())
bool RefBoolStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&boolean, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[2].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 3)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[3].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 4)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[4].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 5)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[5].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136a080  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15 {
// GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15: under memory context 0x12, prepares the output, fills it from
// this object's data, then resets output slots 1 to 5 (those below this object's
// count) to the shared empty value. Always returns true.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15
{
    explicit ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct SlotValue
{
    union
    {
        uint64_t raw;            // 00
        uint32_t type;           // 00
    };
    void* data;                  // 08
};

struct SlotOutput
{
    uint8_t pad00[0x08];
    SlotValue* values;           // 08
};

struct SlotSource
{
    uint8_t pad00[0x10];
    void* first;                 // 10
    void* second;                // 18
    uint32_t count;              // 20
};

extern SlotValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar_address();
void atexit_atonexit(void (*func)());
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(SlotOutput* output, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(SlotSource* source, void* first, void* second, SlotValue* values);
void BSScript_Variable_Assign(SlotValue* slot, const SlotValue* value);

inline const SlotValue* EmptySlotValue()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    return &BSScript_Variable_QNoneValue_noneVar;
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(SlotSource* source, SlotOutput* arArgs)
{
    ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15 context(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, source->count);
    GameScript_RefStoryEventArgConverter_ConvertVariable(source, source->first, source->second, arArgs->values);
    if (source->count > 1)
    {
        SlotValue* values = arArgs->values;
        BSScript_Variable_Assign(values + 1, EmptySlotValue());
    }
    if (source->count > 2)
    {
        SlotValue* values = arArgs->values;
        BSScript_Variable_Assign(values + 2, EmptySlotValue());
    }
    if (source->count > 3)
    {
        SlotValue* values = arArgs->values;
        BSScript_Variable_Assign(values + 3, EmptySlotValue());
    }
    if (source->count > 4)
    {
        SlotValue* values = arArgs->values;
        BSScript_Variable_Assign(values + 4, EmptySlotValue());
    }
    if (source->count > 5)
    {
        SlotValue* values = arArgs->values;
        BSScript_Variable_Assign(values + 5, EmptySlotValue());
    }
    context.Restore();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15

// @f4 0x14136a4a0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class BGSStoryEvent;
class TESForm;
class BGSLocation;

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			unsigned __int64 savedValue = uiValue;
			a_other.VarType = savedType;
			unsigned __int64 otherValue = a_other.uiValue;
			a_other.uiValue = savedValue;
			uiValue = otherValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	void* pScrapHeap;                 // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int padSize;             // 14
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

extern "C"
{
	extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;  // QNoneValue's cached none value  // src: PDB 1.10.155
	extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;        // its one-time init guard  // src: PDB 1.10.155
}

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(BSScrapArray* apArgs, unsigned int auiSize);

namespace GameScript
{
	// Converters that pull one argument out of the story event.  // src: PDB 1.10.155
	struct RefStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct FormStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct LocationStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct UIntStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct EmptyStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};
}

// BGSStoryEvent::QForm  // src: PDB 1.10.155
TESForm* BGSStoryEvent_QForm(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BGSStoryEvent::QLocation  // src: PDB 1.10.155
BGSLocation* BGSStoryEvent_QLocation(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BSScript::Internal::CreateVarFromValue<TESForm>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BSScript::Variable* apVar, TESForm* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Internal::CreateVarFromValue<BGSLocation>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BSScript::Variable* apVar, BGSLocation* apObject, BSScript::IVirtualMachine* apVM);

// RefStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_RefStoryEventArgConverter_ConvertVariable(
	const GameScript::RefStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// UIntStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_UIntStoryEventArgConverter_ConvertVariable(
	const GameScript::UIntStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);

// BSScript::Variable::Assign  // src: PDB 1.10.155
void BSScript_Variable_Assign(BSScript::Variable* a_this, BSScript::Variable* a_rhs);

// atexit destructor of the cached none value  // src: PDB 1.10.155
void __cdecl atexit_BSScript_Variable_QNoneValue_noneVar(void);

// atexit  // src: PDB 1.10.155
int __cdecl atexit_atonexit(void (__cdecl*)(void));

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

namespace GameScript
{
	// The story event plus one converter per script argument.  // src: PDB 1.10.155
	class StoryEventArguments
	{
	public:
		RefStoryEventArgConverter Arg1Converter;       // 00
		FormStoryEventArgConverter Arg2Converter;      // 04
		LocationStoryEventArgConverter Arg3Converter;  // 08
		UIntStoryEventArgConverter Arg4Converter;      // 0c
		EmptyStoryEventArgConverter Arg5Converter;     // 10
		EmptyStoryEventArgConverter Arg6Converter;     // 14
		BGSStoryEvent* TheEvent;                       // 18
		BSScript::IVirtualMachine* rVM;                // 20
		unsigned int uiArgCount;                       // 28

		bool operator()(BSScrapArray& arArgs) const;
	};
}

// GameScript::StoryEventArguments::operator()  // src: PC_PDB_2019 0x14136a4a0
bool GameScript::StoryEventArguments::operator()(BSScrapArray& arArgs) const
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, uiArgCount);

	GameScript_RefStoryEventArgConverter_ConvertVariable(&Arg1Converter, TheEvent, rVM, arArgs.pBuffer);

	if (uiArgCount > 1)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 1;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&varValue, BGSStoryEvent_QForm(TheEvent, Arg2Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 2)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 2;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&varValue, BGSStoryEvent_QLocation(TheEvent, Arg3Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 3)
		GameScript_UIntStoryEventArgConverter_ConvertVariable(&Arg4Converter, TheEvent, rVM, arArgs.pBuffer + 3);

	if (uiArgCount > 4)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
		{
			BSScript_Variable_QNoneValue_local_static_guard |= 1;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.pComplexTypeInfo = nullptr;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
			atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
		}
		BSScript_Variable_Assign(pArgs + 4, &BSScript_Variable_QNoneValue_noneVar);
	}

	if (uiArgCount > 5)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
		{
			BSScript_Variable_QNoneValue_local_static_guard |= 1;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.pComplexTypeInfo = nullptr;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
			atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
		}
		BSScript_Variable_Assign(pArgs + 5, &BSScript_Variable_QNoneValue_noneVar);
	}

	etMemContextS = scope.saved;
	return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16

// @f4 0x14136ace0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}


template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~StoryEventMemoryContext() { etMemContextS = previous; }

private:
    int previous;
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_UIntStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();

struct RefUIntStoryEventArguments
{
    uint32_t reference;
    uint32_t unsignedValue;
    uint8_t unusedConverters[8];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x14136ace0 (ref/unsigned specialization of StoryEventArguments::operator())
bool RefUIntStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&unsignedValue, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[2].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 3)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[3].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 4)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[4].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 5)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[5].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20

// @f4 0x14136aec0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave_GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter
{
	explicit ContextSave_GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct SlotValue
{
	union
	{
		void* data;
		uint32_t count;
	};
	void* extra;
};

struct SlotArray
{
	SlotValue slots[6];
};

struct SlotTarget
{
	void* unk00;
	SlotArray* slots;
};

struct SlotSource
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	uint32_t slotCount;
};

extern SlotValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void atexit_atonexit(void (*func)());
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(SlotTarget* target, uint32_t count);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(SlotSource* source, void* a, void* b, SlotArray* slots);
void BSScript_Variable_Assign(SlotValue* dest, const SlotValue* src);

static const SlotValue& EmptySlot()
{
	if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
	{
		BSScript_Variable_QNoneValue_local_static_guard |= 1;
		BSScript_Variable_QNoneValue_noneVar.data = 0;
		BSScript_Variable_QNoneValue_noneVar.count = 0;
		BSScript_Variable_QNoneValue_noneVar.extra = 0;
		atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
	}
	return BSScript_Variable_QNoneValue_noneVar;
}

bool GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(SlotSource* source, SlotTarget* arArgs)
{
	ContextSave_GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter save(0x12);
	BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, source->slotCount);
	GameScript_UIntStoryEventArgConverter_ConvertVariable(source, source->unk10, source->unk18, arArgs->slots);
	if (source->slotCount > 1)
	{
		SlotArray* slots = arArgs->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[1];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 2)
	{
		SlotArray* slots = arArgs->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[2];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 3)
	{
		SlotArray* slots = arArgs->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[3];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 4)
	{
		SlotArray* slots = arArgs->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[4];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 5)
	{
		SlotArray* slots = arArgs->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[5];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	save.Restore();
	return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136b0d0  game/script/BGSGameScriptUtils.cpp:56
bool GameScript_SuspendedScript_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_SaveSuspendedScriptArrayFunctor_operator_call(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_SaveSuspendedScriptArrayFunctor_operator_call(void* argument)
{
    enabled = enabled && GameScript_SuspendedScript_Save(argument, item);
    return enabled != false;
}

// @f4 0x14136b110
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_336031de {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_336031de {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_336031de* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_336031de* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_336031de* CachedErrorMessageImpl_336031de::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_336031de

// @f4 0x14136b180
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3f05b228 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3f05b228 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3f05b228* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3f05b228* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3f05b228* CachedErrorMessageImpl_3f05b228::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3f05b228

// @f4 0x14136b1f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4ae70dc3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4ae70dc3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4ae70dc3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4ae70dc3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4ae70dc3* CachedErrorMessageImpl_4ae70dc3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4ae70dc3

// @f4 0x14136b260
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7294799d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7294799d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7294799d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7294799d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7294799d* CachedErrorMessageImpl_7294799d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7294799d

// @f4 0x14136b2d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b3124df4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b3124df4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b3124df4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b3124df4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b3124df4* CachedErrorMessageImpl_b3124df4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b3124df4

// @f4 0x14136b340
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d523c09a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d523c09a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d523c09a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d523c09a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d523c09a* CachedErrorMessageImpl_d523c09a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d523c09a

// @f4 0x14136b3b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d889a3e5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d889a3e5 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d889a3e5* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d889a3e5* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d889a3e5* CachedErrorMessageImpl_d889a3e5::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d889a3e5

// @f4 0x14136b420
namespace ns_std_Func_impl_scalar_deleting_dtor_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_FormStoryEventArgConverter_EmptyStoryEventArgConverter(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136b470
namespace ns_std_Func_impl_scalar_deleting_dtor_KeywordStoryEventArgConverter {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSScript
{
class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class StoryEventArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    StoryEventArgumentsCallback* std_Func_impl_scalar_deleting_dtor_KeywordStoryEventArgConverter(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
StoryEventArgumentsCallback* StoryEventArgumentsCallback::std_Func_impl_scalar_deleting_dtor_KeywordStoryEventArgConverter(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_KeywordStoryEventArgConverter

// @f4 0x14136b4c0
namespace ns_std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136b510
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136b560
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136b5b0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136b600
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136b650
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136b6a0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_BSScrapArray[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArrayCallable
{
    const void* const* dispatch;
    ScriptArrayCallable* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(uint32_t flags);
};

ScriptArrayCallable* ScriptArrayCallable::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(uint32_t flags)
{
    dispatch = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136b6f0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136b740
namespace ns_std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_BoolStoryEventArgConverter(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136b790
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136b7e0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136b830
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x14136b880
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x14136b8d0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x14136b920
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
extern char std_Func_base_vftable_BSScrapArray;                 // ??_7?$_Func_base@_NAEAV?$BSScrapArray@VVariable@BSScript@@@@...@@std@@6B@
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00

    Cls* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(uint32_t flags);
};

Cls* Cls::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(uint32_t flags)
{
    vtbl = &std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x14136b970
namespace ns_std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_BoolStoryEventArgConverter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_BoolStoryEventArgConverter(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136b9c0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x14136ba10
namespace ns_std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_FormStoryEventArgConverter {
namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> StoryEventCallable;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StoryEventCallable* std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_FormStoryEventArgConverter(StoryEventCallable* callable, uint32_t destructionFlags)
{
    callable->StoryEventCallable::~StoryEventCallable();
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callable, false);
    }
    return callable;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x14136ba60
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x14136bab0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x14136bb00
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x14136bb50
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x14136bba0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x14136bbf0
namespace ns_std_Func_impl_scalar_deleting_dtor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_BSScrapArray[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptCallback
{
    const void* const* dispatch;
    ScriptCallback* std_Func_impl_scalar_deleting_dtor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(uint32_t deletionFlags);
};

ScriptCallback* ScriptCallback::std_Func_impl_scalar_deleting_dtor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(uint32_t deletionFlags)
{
    dispatch = std_Func_base_vftable_BSScrapArray;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136bc40  bscore/BSTArray.inl:584
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils {
struct Object;
struct SuspendedScript;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct SuspendedScript
{
	unsigned int u0;
	char pad04[0x4];
	IVirtualMachine* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	IVirtualMachine* p8;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils(Object* apThis, SuspendedScript* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aValue->u0;
	v1->p8 = aValue->p8;
	IVirtualMachine* v2 = aValue->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils

// @f4 0x14136bd60  game/script/BGSGameScriptUtils.cpp:84
namespace ns_GameScript_EmptyStoryEventArgConverter_ConvertVariable {
// GameScript_EmptyStoryEventArgConverter_ConvertVariable: script native returning "none": hands a shared empty script variable (created
// on first use and destroyed at exit) to the result.

struct EmptyVariable
{
    union
    {
        unsigned long long type;
        unsigned int typeLow;
    };
    unsigned long long value;
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern EmptyVariable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*a_function)());

struct VariableResult;

void BSScript_Variable_Assign(VariableResult* a_result, const EmptyVariable* a_value);

void GameScript_EmptyStoryEventArgConverter_ConvertVariable(void* a_vm, unsigned int a_stackID, void* a_unused, VariableResult* arVariable)
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.typeLow = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    BSScript_Variable_Assign(arVariable, &BSScript_Variable_QNoneValue_noneVar);
}
}   // namespace ns_GameScript_EmptyStoryEventArgConverter_ConvertVariable

// @f4 0x14136bdc0  game/script/BGSGameScriptUtils.cpp:136
namespace ns_GameScript_FormStoryEventArgConverter_ConvertVariable {
// The two type names below are the ones the binary's own symbol map uses in the call's mangled name,
// and the call is reproduced with that name so it binds to its original address.

struct Variable
{
    void* first;
    void* second;
};

struct LocalVM;

struct FormStoryEventArgConverter
{
    uint32_t uiVarIndex;
    void ConvertVariable(void* object, LocalVM* vm, Variable* result);
};

void* BGSStoryEvent_QForm(void* object, uint32_t type);
Variable* BindScriptObject(Variable* variable, void* object, LocalVM* vm);
void BSScript_Variable_Cleanup(Variable* variable);

// Exchanges the two words of each variable.
static inline void SwapVariable(Variable& left, Variable& right)
{
    void* first = left.first;
    left.first = right.first;
    right.first = first;

    void* second = right.second;
    right.second = left.second;
    left.second = second;
}

void FormStoryEventArgConverter::ConvertVariable(void* aEvent, LocalVM* arVM, Variable* arVariable)
{
    Variable value;
    BindScriptObject(&value, BGSStoryEvent_QForm(aEvent, uiVarIndex), arVM);
    SwapVariable(*arVariable, value);
    BSScript_Variable_Cleanup(&value);
}
}   // namespace ns_GameScript_FormStoryEventArgConverter_ConvertVariable

// @f4 0x14136bea0  game/script/BGSGameScriptUtils.cpp:152
namespace ns_GameScript_LocationStoryEventArgConverter_ConvertVariable {


namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        Variable() throw() {}
        ~Variable() throw() { Cleanup(); }

        void Swap(Variable& arOther) throw()
        {
            std::swap(VarType, arOther.VarType);
            std::swap(uiValue, arOther.uiValue);
        }

    private:
        void Cleanup();

    public:
        TypeInfo VarType;           // 0x00
        uint64_t uiValue;           // 0x08
    };
}

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM) throw();

struct LocationStoryEventArgConverter
{
    uint32_t uiVarIndex;

    void GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

// GameScript::`anonymous namespace'::LocationStoryEventArgConverter::ConvertVariable (PC_PDB_2019 0x14136bea0)
void LocationStoryEventArgConverter::GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var(BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(aEvent.QForm(uiVarIndex), arVM));
    var.Swap(arVariable);
}
}   // namespace ns_GameScript_LocationStoryEventArgConverter_ConvertVariable

// @f4 0x14136c0a0  bsscript/bsscripttypetraitsobject.inl:433
void BSScript_Internal_CreateVarFromValue_BGSKeyword(void* apThis);

void* BSScript_TypeTraits_BGSKeyword_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSKeyword(apThis);
	return apThis;
}

// @f4 0x14136c0d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_336031de_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_336031de_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg

// @f4 0x14136c150  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_3f05b228_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_3f05b228_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg

// @f4 0x14136c1d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_4ae70dc3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_4ae70dc3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg

// @f4 0x14136c250  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_7294799d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_7294799d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg

// @f4 0x14136c2d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_GetErrorMsg {
void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};


typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct QuestTrackingErrorFunctor
{
    static void Print(BSFixedString& arMessage, const char* apTypeName)
    {
        ErrorText message;
        message.SPrintF("Cannot convert \"%s\" to a form for quest tracking - no quest will be tracked", apTypeName);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppTypeName); }

    const char* const* ppTypeName;
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedQuestTrackingErrorMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    QuestTrackingErrorFunctor functor;
    mutable BSFixedString sCachedMessage;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit(void (*apFunc)());

// src: PC_PDB_2019 0x14136c2d0 (GetErrorMsg specialization for the quest-tracking lambda)
void CachedQuestTrackingErrorMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_GetErrorMsg

// @f4 0x14136c3a0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_d523c09a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_d523c09a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg

// @f4 0x14136c420  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptUtils_lambda_d889a3e5_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptUtils_lambda_d889a3e5_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg

// @f4 0x14136c570  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 4, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils

// @f4 0x14136c5f0  bscore/bsstring.h:813
namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x14136c620  bscore/bsstring.h:717
namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_Set {
struct StaticString {
    char buf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > cap) {
        data = buf;
        cap = 0x208;
        if (auiMaxLen > 0x208) {
            auiMaxLen = 0x208;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (data) {
        if (apString) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (apString + slen > data && data + copyCap > apString) {
                    memmove_s(data, copyCap, apString, slen);
                } else {
                    memcpy_s(data, copyCap, apString, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (auiMaxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_Set

// @f4 0x14136c780  bscore/bsstring.h:779
struct BSString {
    uint8_t inlineBuf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int BSString::Format(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x208;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}

// @f4 0x14136c8b0  VC/functional:239
namespace ns_std_Func_impl_Copy_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Copy_FormStoryEventArgConverter_EmptyStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136c940  VC/functional:239
namespace ns_std_Func_impl_Copy_KeywordStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_KeywordStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f14(o.f14), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_KeywordStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Copy_KeywordStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_KeywordStoryEventArgConverter

// @f4 0x14136c9f0  VC/functional:239
namespace ns_std_Func_impl_Copy_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Copy_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136ca80  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136cb10  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_15[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_15), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136cbb0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_4[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_4), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136cc50  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136cce0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136cd70  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_17[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_17), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136ce10  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_13[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_13), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136ceb0  VC/functional:239
namespace ns_std_Func_impl_Copy_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_LocationStoryEventArgConverter_BoolStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_LocationStoryEventArgConverter_BoolStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Copy_LocationStoryEventArgConverter_BoolStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136cf50  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_9[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_9), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136cff0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_18[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_18), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136d730  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct StoryEventScrapAllocator {
    StoryEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<Ref, UInt, Empty, Empty, Empty, Empty>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_12;

// GameScript::StoryEventArguments<Ref, UInt, Empty...>, the callable the function object holds.
struct RefUIntStoryEventArguments {
    uint32_t eventType;
    uint32_t refHandle;
    uint64_t emptyConverters;
    void* vm;
    void* questObject;
    uint32_t value;
};

struct RefUIntStoryEventFuncImpl {
    const void* vtable;
    RefUIntStoryEventArguments callable;
    StoryEventScrapAllocator allocator;

    RefUIntStoryEventFuncImpl* _Copy(void* where) const;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<...>>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
RefUIntStoryEventFuncImpl* RefUIntStoryEventFuncImpl::_Copy(void* where) const
{
    StoryEventScrapAllocator allocator;
    RefUIntStoryEventFuncImpl* copy = static_cast<RefUIntStoryEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<RefUIntStoryEventFuncImpl*>(allocator.allocate(sizeof(RefUIntStoryEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_12;
        copy->callable.eventType = this->callable.eventType;
        copy->callable.refHandle = this->callable.refHandle;
        copy->callable.vm = this->callable.vm;
        copy->callable.questObject = this->callable.questObject;
        copy->callable.value = this->callable.value;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x14136d850  VC/functional:239
namespace ns_std_Func_impl_Delete_this_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct FormStoryEventArgumentsFuncImpl
{
    virtual FormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual FormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~FormStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void FormStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136d8b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_KeywordStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct RefStoryEventArgConverter
{
    RefStoryEventArgConverter() : state(0) {}
    RefStoryEventArgConverter(const RefStoryEventArgConverter&) {}
    ~RefStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct KeywordStoryEventArgumentsFuncImpl
{
    virtual KeywordStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual KeywordStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~KeywordStoryEventArgumentsFuncImpl() {}

    void* callee;
    RefStoryEventArgConverter allocator;
};

void KeywordStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    RefStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_KeywordStoryEventArgConverter

// @f4 0x14136d910  VC/functional:239
namespace ns_std_Func_impl_Delete_this_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_GetThreadScrapHeap(void* heap);
void ScrapHeap_Deallocate(void* block, void* object);

struct FunctionImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this();
    virtual void Destroy(bool freeMemory);
};

// Destroys the object through its virtual destructor slot, then, when asked, returns its memory to the heap.
void std_Func_impl_Delete_this_GameScript(FunctionImpl* object, bool _Deallocate)
{
    object->Destroy(false);

    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136d970  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationFormStoryEventArgumentsFuncImpl
{
    virtual LocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void LocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136d9d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct UIntStoryEventArgConverter
{
    UIntStoryEventArgConverter() : state(0) {}
    UIntStoryEventArgConverter(const UIntStoryEventArgConverter&) {}
    ~UIntStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    UIntStoryEventArgConverter allocator;
};

void LocationFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    UIntStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136da30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct RefStoryEventArgConverter
{
    RefStoryEventArgConverter() : state(0) {}
    RefStoryEventArgConverter(const RefStoryEventArgConverter&) {}
    ~RefStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationRefRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    RefStoryEventArgConverter allocator;
};

void LocationRefRefStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    RefStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136da90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void LocationRefStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136daf0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefStoryEventArgumentsFuncImpl
{
    virtual RefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefRefStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136db50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct FormStoryEventArgConverter
{
    FormStoryEventArgConverter() : state(0) {}
    FormStoryEventArgConverter(const FormStoryEventArgConverter&) {}
    ~FormStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    FormStoryEventArgConverter allocator;
};

void RefRefFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    FormStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136dbb0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct FormStoryEventArgConverter
{
    FormStoryEventArgConverter() : state(0) {}
    FormStoryEventArgConverter(const FormStoryEventArgConverter&) {}
    ~FormStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    FormStoryEventArgConverter allocator;
};

void RefRefFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    FormStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136dc10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationBoolStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationBoolStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136dc70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136dcd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136dd30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x14136dd90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x14136ddf0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefRefLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x14136de50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct UIntStoryEventArgConverter
{
    UIntStoryEventArgConverter() : state(0) {}
    UIntStoryEventArgConverter(const UIntStoryEventArgConverter&) {}
    ~UIntStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    UIntStoryEventArgConverter allocator;
};

void RefRefUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    UIntStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x14136deb0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_RefStoryEventArgConverter_BoolStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefBoolStoryEventArgumentsFuncImpl
{
    virtual RefBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefBoolStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136df10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefStoryEventArgumentsFuncImpl
{
    virtual RefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x14136df70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_RefStoryEventArgConverter_FormStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefFormStoryEventArgumentsFuncImpl
{
    virtual RefFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefFormStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x14136dfd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefFormLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefFormLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x14136e030  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct LocationStoryEventArgConverter
{
    LocationStoryEventArgConverter() : state(0) {}
    LocationStoryEventArgConverter(const LocationStoryEventArgConverter&) {}
    ~LocationStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    LocationStoryEventArgConverter allocator;
};

void RefLocationLocationStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    LocationStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x14136e090  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x14136e0f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct FormStoryEventArgConverter
{
    FormStoryEventArgConverter() : state(0) {}
    FormStoryEventArgConverter(const FormStoryEventArgConverter&) {}
    ~FormStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    FormStoryEventArgConverter allocator;
};

void RefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    FormStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18

// @f4 0x14136e150  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefUIntStoryEventArgumentsFuncImpl
{
    virtual RefUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void RefUIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x14136e1b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct EmptyStoryEventArgConverter
{
    EmptyStoryEventArgConverter() : state(0) {}
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter&) {}
    ~EmptyStoryEventArgConverter() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct UIntStoryEventArgumentsFuncImpl
{
    virtual UIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual UIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~UIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    EmptyStoryEventArgConverter allocator;
};

void UIntStoryEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    EmptyStoryEventArgConverter al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e210  VC/functional:239
namespace ns_std_Func_impl_Do_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter(void*);

void std_Func_impl_Do_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e220  VC/functional:239
namespace ns_std_Func_impl_Do_call_KeywordStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter(void*);

void std_Func_impl_Do_call_KeywordStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_KeywordStoryEventArgConverter

// @f4 0x14136e230  VC/functional:239
namespace ns_std_Func_impl_Do_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(void*);

void std_Func_impl_Do_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e240  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136e250  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136e260  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136e270  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136e280  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136e290  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136e2a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136e2b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(void*);

void std_Func_impl_Do_call_LocationStoryEventArgConverter_BoolStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136e2c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136e2d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136e2e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x14136e2f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x14136e300  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x14136e310  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x14136e320  VC/functional:239
namespace ns_std_Func_impl_Do_call_RefStoryEventArgConverter_BoolStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_BoolStoryEventArgConverter(void*);

void std_Func_impl_Do_call_RefStoryEventArgConverter_BoolStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_BoolStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136e330  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x14136e340  VC/functional:239
namespace ns_std_Func_impl_Do_call_RefStoryEventArgConverter_FormStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_FormStoryEventArgConverter(void*);

void std_Func_impl_Do_call_RefStoryEventArgConverter_FormStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_FormStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x14136e350  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x14136e360  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x14136e370  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x14136e380  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18

// @f4 0x14136e390  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20(void*);

void std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x14136e3a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(void*);

void std_Func_impl_Do_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e3b0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils(void* value)
{
    return value;
}

// @f4 0x14136e3c0  VC/xrefwrap:321
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get_BGSGameScriptUtils_2(void* self)
{
    return self;
}

// @f4 0x14136e3d0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_3(void* value)
{
    return value;
}

// @f4 0x14136e3e0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_4(void* value)
{
    return value;
}

// @f4 0x14136e3f0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_5(void* value)
{
    return value;
}

// @f4 0x14136e400  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_6(void* value)
{
    return value;
}

// @f4 0x14136e410  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_7(void* value)
{
    return value;
}

// @f4 0x14136e420  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_8(void* value)
{
    return value;
}

// @f4 0x14136e430  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_9(void* value)
{
    return value;
}

// @f4 0x14136e440  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_10(void* value)
{
    return value;
}

// @f4 0x14136e450  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_11(void* value)
{
    return value;
}

// @f4 0x14136e460  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_12(void* value)
{
    return value;
}

// @f4 0x14136e470  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_13(void* value)
{
    return value;
}

// @f4 0x14136e480  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_14(void* value)
{
    return value;
}

// @f4 0x14136e490  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_15(void* value)
{
    return value;
}

// @f4 0x14136e4a0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_16(void* value)
{
    return value;
}

// @f4 0x14136e4b0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_17(void* value)
{
    return value;
}

// @f4 0x14136e4c0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_18(void* value)
{
    return value;
}

// @f4 0x14136e4d0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_19(void* value)
{
    return value;
}

// @f4 0x14136e4e0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_20(void* value)
{
    return value;
}

// @f4 0x14136e4f0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_21(void* value)
{
    return value;
}

// @f4 0x14136e500  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_22(void* value)
{
    return value;
}

// @f4 0x14136e510  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_23(void* value)
{
    return value;
}

// @f4 0x14136e520  VC/xrefwrap:321
// Returns the given pointer unchanged.
void* std_Callable_base_Get_BGSGameScriptUtils_24(void* value)
{
    return value;
}

// @f4 0x14136e530  VC/xrefwrap:326
// Returns the given pointer unchanged.
void* std_Callable_base_Get_BGSGameScriptUtils_25(void* value)
{
    return value;
}

// @f4 0x14136e540  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_26(void* value)
{
    return value;
}

// @f4 0x14136e550  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_27(void* value)
{
    return value;
}

// @f4 0x14136e560  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_28(void* value)
{
    return value;
}

// @f4 0x14136e570  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_29(void* value)
{
    return value;
}

// @f4 0x14136e580  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_30(void* value)
{
    return value;
}

// @f4 0x14136e590  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_31(void* value)
{
    return value;
}

// @f4 0x14136e5a0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_32(void* value)
{
    return value;
}

// @f4 0x14136e5b0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_33(void* value)
{
    return value;
}

// @f4 0x14136e5c0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_34(void* value)
{
    return value;
}

// @f4 0x14136e5d0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_35(void* value)
{
    return value;
}

// @f4 0x14136e5e0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_36(void* value)
{
    return value;
}

// @f4 0x14136e5f0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_37(void* value)
{
    return value;
}

// @f4 0x14136e600  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_38(void* value)
{
    return value;
}

// @f4 0x14136e610  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_39(void* value)
{
    return value;
}

// @f4 0x14136e620  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_40(void* value)
{
    return value;
}

// @f4 0x14136e630  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_41(void* value)
{
    return value;
}

// @f4 0x14136e640  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_42(void* value)
{
    return value;
}

// @f4 0x14136e650  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_43(void* value)
{
    return value;
}

// @f4 0x14136e660  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_44(void* value)
{
    return value;
}

// @f4 0x14136e670  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_45(void* value)
{
    return value;
}

// @f4 0x14136e680  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_46(void* value)
{
    return value;
}

// @f4 0x14136e690  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_47(void* value)
{
    return value;
}

// @f4 0x14136e6a0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_48(void* value)
{
    return value;
}

// @f4 0x14136e6b0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_49(void* value)
{
    return value;
}

// @f4 0x14136e6c0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_50(void* value)
{
    return value;
}

// @f4 0x14136e6d0  VC/xrefwrap:326
void* std_Callable_base_Get_BGSGameScriptUtils_51(void* value)
{
    return value;
}

// @f4 0x14136e6e0  VC/xrefwrap:321
void* std_Callable_base_Get_BGSGameScriptUtils_52(void* value)
{
    return value;
}

// @f4 0x14136e6f0  VC/functional:239
namespace ns_std_Func_impl_Get_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_FormStoryEventArgConverter_EmptyStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e700  VC/functional:239
namespace ns_std_Func_impl_Get_KeywordStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_KeywordStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_KeywordStoryEventArgConverter

// @f4 0x14136e710  VC/functional:239
namespace ns_std_Func_impl_Get_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e720  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136e730  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136e740  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136e750  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136e760  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136e770  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136e780  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136e790  VC/functional:239
namespace ns_std_Func_impl_Get_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_LocationStoryEventArgConverter_BoolStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136e7a0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136e7b0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136e7c0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x14136e7d0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x14136e7e0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x14136e7f0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x14136e800  VC/functional:239
namespace ns_std_Func_impl_Get_RefStoryEventArgConverter_BoolStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_RefStoryEventArgConverter_BoolStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136e810  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x14136e820  VC/functional:239
namespace ns_std_Func_impl_Get_RefStoryEventArgConverter_FormStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_RefStoryEventArgConverter_FormStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x14136e830  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x14136e840  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x14136e850  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x14136e860  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18

// @f4 0x14136e870  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x14136e880  VC/functional:239
namespace ns_std_Func_impl_Get_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e890  VC/functional:239
namespace ns_std_Func_impl_Move_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Move_FormStoryEventArgConverter_EmptyStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136e920  VC/functional:239
namespace ns_std_Func_impl_Move_KeywordStoryEventArgConverter {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

// std::_Func_impl<_Callable_obj<StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* std_Func_impl_vftable_KeywordStoryEventArgConverter[];

// BSTThreadScrapSTLAllocator<void>: allocates from the thread's scrap heap.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* Allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
};

// The callable: the story event argument converters and their state.
struct StoryEventArguments {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    const void* unk18;
    const void* unk20;
    uint32_t unk28;

    StoryEventArguments(const StoryEventArguments& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }
};

struct FuncBase {
    const void* const* vtable;

    FuncBase(const void* const* table) : vtable(table) {}
};

struct StoryEventFuncImpl : FuncBase {
    StoryEventArguments callee;
    ScrapAllocator allocator;

    StoryEventFuncImpl(const StoryEventArguments& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(std_Func_impl_vftable_KeywordStoryEventArgConverter), callee(value), allocator(alloc)
    {
    }

    StoryEventFuncImpl* std_Func_impl_Move_KeywordStoryEventArgConverter(void* where);
};

// _Copy: copies this function object into where, or into a new scrap-heap block when where is null.
StoryEventFuncImpl* StoryEventFuncImpl::std_Func_impl_Move_KeywordStoryEventArgConverter(void* _Where)
{
    _Where = _Where ? _Where : ScrapAllocator().Allocate(sizeof(StoryEventFuncImpl));
    ::new (_Where) StoryEventFuncImpl(callee);
    return static_cast<StoryEventFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_KeywordStoryEventArgConverter

// @f4 0x14136e9d0  VC/functional:239
namespace ns_std_Func_impl_Move_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Move_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136ea60  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_16), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136eaf0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_15[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_15), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136eb90  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_4[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_4), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136ec30  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_5), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136ecc0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_8), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136ed50  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_17[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_17), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136edf0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_13[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_13), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136ee90  VC/functional:239
namespace ns_std_Func_impl_Move_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_LocationStoryEventArgConverter_BoolStoryEventArgConverter[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_LocationStoryEventArgConverter_BoolStoryEventArgConverter), kCallable(a) {}
};

void* std_Func_impl_Move_LocationStoryEventArgConverter_BoolStoryEventArgConverter(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136ef30  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_9[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_9), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136efd0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_18[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_18), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136f830  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];

void* std_Func_impl_Target_type_FormStoryEventArgConverter_EmptyStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_FormStoryEventArgConverter_EmptyStoryEventArgConverter;
}

// @f4 0x14136f840  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_KeywordStoryEventArgConverter[];

void* std_Func_impl_Target_type_KeywordStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_KeywordStoryEventArgConverter;
}

// @f4 0x14136f850  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_LocationStoryEventArgConverter_EmptyStoryEventArgConverter[];

void* std_Func_impl_Target_type_LocationStoryEventArgConverter_EmptyStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_LocationStoryEventArgConverter_EmptyStoryEventArgConverter;
}

// @f4 0x14136f860  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_LocationStoryEventArgConverter_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils()
{
    return GameScript_StoryEventArguments_LocationStoryEventArgConverter_FormStoryEventArgConverter_EmptyStoryEventArgConverter;
}

// @f4 0x14136f870  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2()
{
    return GameScript_StoryEventArguments_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter;
}

// @f4 0x14136f880  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_4[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3()
{
    return GameScript_StoryEventArguments_4;
}

// @f4 0x14136f890  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_5[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4()
{
    return GameScript_StoryEventArguments_5;
}

// @f4 0x14136f8a0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_8[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5()
{
    return GameScript_StoryEventArguments_8;
}

// @f4 0x14136f8b0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_14[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6()
{
    return GameScript_StoryEventArguments_14;
}

// @f4 0x14136f8c0  VC/functional:239
extern char GameScript_StoryEventArguments_13;

char *std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7() { return &GameScript_StoryEventArguments_13; }

// @f4 0x14136f8d0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_LocationStoryEventArgConverter_BoolStoryEventArgConverter[];

void* std_Func_impl_Target_type_LocationStoryEventArgConverter_BoolStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_LocationStoryEventArgConverter_BoolStoryEventArgConverter;
}

// @f4 0x14136f8e0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_9[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8()
{
    return GameScript_StoryEventArguments_9;
}

// @f4 0x14136f8f0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_15[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9()
{
    return GameScript_StoryEventArguments_15;
}
