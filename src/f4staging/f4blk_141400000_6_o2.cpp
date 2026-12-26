// src/f4staging/f4blk_141400000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x141406050
namespace f4m_141406050 {
// The descriptor the caller supplies for the lookup.
struct LookupHandle {
    void*    entry;  // +0x00
    void*    table;  // +0x08
    uint16_t index;  // +0x10
};

// Entry reached through the handle; the form to test sits at +0x100.
struct LookupEntry {
    uint8_t pad[0x100];
    void*   form;  // +0x100
};

// The resolved form carries a one-byte kind selector at +0x1a.
struct ResolvedForm {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t  unk14, unk15, unk16, unk17, unk18, unk19;
    uint8_t  kind;  // +0x1a
};

void* FUN_14008afa0(void* form);
void FUN_14141fa50(void* table, uint16_t index, void**** out);

// FUN_141406050: resolves the form named by the handle, falling back to a
// table lookup when the handle carries no direct entry.
void* FUN_141406050(void* unusedA, void* unusedB, LookupHandle* handle)
{
    void* result = nullptr;
    void** slot = &result;
    void*** holder;

    if (handle->entry != nullptr)
    {
        void* form = FUN_14008afa0(((LookupEntry*)handle->entry)->form);
        if (form != nullptr && ((ResolvedForm*)form)->kind == '-')
            *slot = form;
    }
    else
    {
        holder = &slot;
        FUN_14141fa50(handle->table, handle->index, &holder);
    }

    return result;
}
}   // namespace f4m_141406050

// @f4 0x1414060e0
namespace f4m_1414060e0 {
char* FUN_14008afa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1414060e0(char* arg0, char* arg1)
{
    char* result1 = FUN_14008afa0(arg1);
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 0x2D) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = result1;
        }
    }
}
}   // namespace f4m_1414060e0

// @f4 0x141406110
namespace f4m_141406110 {
uint64_t FUN_14141f270(uint64_t, uint64_t);

uint64_t FUN_141406110(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    FUN_14141f270(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue2;
    return value4;
}
}   // namespace f4m_141406110

// @f4 0x141406160
namespace f4m_141406160 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_14008b090(unsigned __int64);

void FUN_141406160(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_14008b090(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->p0->u0 = v0;
}
}   // namespace f4m_141406160

// @f4 0x141406190
namespace f4m_141406190 {
// src: PC_PDB_2019 0x141406190
// GameScript::`anonymous namespace'::mem_ObjectReference_GetActorsLinkedToMe

extern "C" void* FUN_1413a39d0(void* sret, void* vm);
extern "C" void FUN_1426f0960(void* var);
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" bool FUN_141b10d50(BSTArrayBase* base, void* functor, unsigned int a, unsigned int b);
extern "C" void FUN_14008e440(void* list, void* functor);
extern "C" void FUN_141394f80(void* result, void* array, void* vm);
extern "C" void FUN_141b114b0(void* alloc);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);

// vtables used by the inline functors: src: RTTI
extern char DAT_142c49db8[];
extern char DAT_142db0e20[];

struct Actor;
struct BGSKeyword;

struct TESObjectREFR {
    uint8_t pad[0x100];
    void* extraList;
};

struct ScrapAlloc {
    uint64_t field0;
    uint64_t field1;
    uint32_t field2;
};

struct MyArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

struct ScrapFunctor {
    void* vptr;
    ScrapAlloc* alloc;
};

struct LinkLambda {
    ScrapAlloc* array;
};

struct LinkFunctor {
    void* vptr;
    LinkLambda* lambda;
    BGSKeyword* arg1;
    BGSKeyword* arg2;
};

struct VariableScratch {
    uint64_t field0;
    uint64_t field1;
};

struct ResultScratch {
    union {
        uint64_t word;
        uint32_t dword;
    } first;
    uint64_t second;
};

union EarlyScratch {
    uint64_t typeInfo;
    LinkLambda lambda;
};

union LateScratch {
    VariableScratch var;
    ScrapFunctor sf;
    LinkFunctor lf;
};

struct Frame {
    LateScratch late;
    MyArray array;
};

ResultScratch* FUN_141406190(ResultScratch* out, void* vm, unsigned int stackId,
                             TESObjectREFR* self, BGSKeyword* arg1, BGSKeyword* arg2)
{
    out->first.word = 0;
    out->first.dword = 0;
    out->second = 0;

    EarlyScratch early;
    void* tiRet = FUN_1413a39d0(&early, vm);

    Frame frame;
    uint64_t save0 = out->first.word;
    out->first.word = *(uint64_t*)tiRet;
    frame.late.var.field0 = save0;
    uint64_t save1 = out->second;
    out->second = 0;
    frame.late.var.field1 = save1;
    FUN_1426f0960(&frame.late.var);

    frame.array.alloc.field0 = 0;
    frame.array.alloc.field1 = 0;
    frame.array.alloc.field2 = 0;
    FUN_141b10d00(&frame.array.base);

    frame.late.sf.vptr = DAT_142c49db8;
    frame.late.sf.alloc = &frame.array.alloc;
    unsigned int count = 8;
    FUN_141b10d50(&frame.array.base, &frame.late.sf, count, count);

    void* list = self->extraList;

    early.lambda.array = &frame.array.alloc;

    frame.late.lf.vptr = DAT_142db0e20;
    frame.late.lf.lambda = &early.lambda;
    frame.late.lf.arg1 = arg1;
    frame.late.lf.arg2 = arg2;

    FUN_14008e440(list, &frame.late.lf);
    FUN_141394f80(out, &frame.array, vm);

    if (frame.array.alloc.field1 != 0) {
        FUN_141b114b0(&frame.array.alloc);
        frame.array.base.size = 0;
    }
    FUN_141b10fc0(&frame.array.base);
    return out;
}
}   // namespace f4m_141406190

// @f4 0x1414062c0
namespace f4m_1414062c0 {
// src: PC_PDB_2019 0x1414062c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t FUN_1414062c0(uint64_t a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint8_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint32_t t4;
    uint32_t r5;
    t0 = *(uint8_t*)(a1 + 0x1a);
    if ((((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0) != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0));
        r2 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x600))(((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0), 0);
        if (((uint8_t)r2 == (uint8_t)0x0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
            t4 = *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t3;
            r5 = FUN_141b10d80((uint8_t*)(t3 + (uint64_t)0x18), ((uint8_t*)l18), t4, 8);
            if ((r5 != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + ((uint64_t)r5 * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + ((uint64_t)r5 * (uint64_t)8))) = ((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0);
                    return 1;
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1414062c0

// @f4 0x141406360
namespace f4m_141406360 {
// src: PC_PDB_2019 0x141406190
// GameScript::`anonymous namespace'::mem_ObjectReference_GetActorsLinkedToMe

extern "C" void* FUN_141444030(void* sret, void* vm);
extern "C" void FUN_1426f0960(void* var);
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" bool FUN_141b10d50(BSTArrayBase* base, void* functor, unsigned int a, unsigned int b);
extern "C" void FUN_14008e440(void* list, void* functor);
extern "C" void FUN_14141ff50(void* result, void* array, void* vm);
extern "C" void FUN_141b114b0(void* alloc);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);

// vtables used by the inline functors: src: RTTI
extern char DAT_142c49db8[];
extern char DAT_142db0e38[];

struct Actor;
struct BGSKeyword;

struct TESObjectREFR {
    uint8_t pad[0x100];
    void* extraList;
};

struct ScrapAlloc {
    uint64_t field0;
    uint64_t field1;
    uint32_t field2;
};

struct MyArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

struct ScrapFunctor {
    void* vptr;
    ScrapAlloc* alloc;
};

struct LinkLambda {
    ScrapAlloc* array;
};

struct LinkFunctor {
    void* vptr;
    LinkLambda* lambda;
    BGSKeyword* arg1;
    BGSKeyword* arg2;
};

struct VariableScratch {
    uint64_t field0;
    uint64_t field1;
};

struct ResultScratch {
    union {
        uint64_t word;
        uint32_t dword;
    } first;
    uint64_t second;
};

union EarlyScratch {
    uint64_t typeInfo;
    LinkLambda lambda;
};

union LateScratch {
    VariableScratch var;
    ScrapFunctor sf;
    LinkFunctor lf;
};

struct Frame {
    LateScratch late;
    MyArray array;
};

ResultScratch* FUN_141406360(ResultScratch* out, void* vm, unsigned int stackId,
                             TESObjectREFR* self, BGSKeyword* arg1, BGSKeyword* arg2)
{
    out->first.word = 0;
    out->first.dword = 0;
    out->second = 0;

    EarlyScratch early;
    void* tiRet = FUN_141444030(&early, vm);

    Frame frame;
    uint64_t save0 = out->first.word;
    out->first.word = *(uint64_t*)tiRet;
    frame.late.var.field0 = save0;
    uint64_t save1 = out->second;
    out->second = 0;
    frame.late.var.field1 = save1;
    FUN_1426f0960(&frame.late.var);

    frame.array.alloc.field0 = 0;
    frame.array.alloc.field1 = 0;
    frame.array.alloc.field2 = 0;
    FUN_141b10d00(&frame.array.base);

    frame.late.sf.vptr = DAT_142c49db8;
    frame.late.sf.alloc = &frame.array.alloc;
    unsigned int count = 8;
    FUN_141b10d50(&frame.array.base, &frame.late.sf, count, count);

    void* list = self->extraList;

    early.lambda.array = &frame.array.alloc;

    frame.late.lf.vptr = DAT_142db0e38;
    frame.late.lf.lambda = &early.lambda;
    frame.late.lf.arg1 = arg1;
    frame.late.lf.arg2 = arg2;

    FUN_14008e440(list, &frame.late.lf);
    FUN_14141ff50(out, &frame.array, vm);

    if (frame.array.alloc.field1 != 0) {
        FUN_141b114b0(&frame.array.alloc);
        frame.array.base.size = 0;
    }
    FUN_141b10fc0(&frame.array.base);
    return out;
}
}   // namespace f4m_141406360

// @f4 0x141406490
namespace f4m_141406490 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointers.
struct PointerScrapArray_141406490 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
        if (index != 0xFFFFFFFF)
            new (&static_cast<void**>(data)[index]) void*(a_item);
        return index;
    }
};

// Something that collects pointers into a scrap array it does not own.
struct PointerCollector_141406490 {
    PointerScrapArray_141406490* m_array;

    uint32_t FUN_141406490(void* a_item);
};

// Appends a_item to the collector's array (nothing is stored when the array could not grow); always returns 1, so
// the caller goes on to the next item.
uint32_t PointerCollector_141406490::FUN_141406490(void* a_item)
{
    m_array->Push(a_item);
    return 1;
}
}   // namespace f4m_141406490

// @f4 0x141406510
namespace f4m_141406510 {
namespace BSScript { class IVirtualMachine; }

extern float DAT_14381d0f4;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleX" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleX(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return DAT_14381d0f4 * apRef->data.Angle.x;
}

}
}   // namespace f4m_141406510

// @f4 0x141406530
namespace f4m_141406530 {
namespace BSScript { class IVirtualMachine; }

extern float DAT_14381d0f4;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleY" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleY(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return DAT_14381d0f4 * apRef->data.Angle.y;
}

}
}   // namespace f4m_141406530

// @f4 0x141406550
namespace f4m_141406550 {
namespace BSScript { class IVirtualMachine; }

extern float DAT_14381d0f4;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleZ" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleZ(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return DAT_14381d0f4 * apRef->data.Angle.z;
}

}
}   // namespace f4m_141406550

// @f4 0x141406570
namespace f4m_141406570 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142da8308[];

class Source_141406570
{
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual bool V21(void* key, bool* result);
};

struct Context_141406570
{
    char pad00[0x48];
    Source_141406570 source;           // 0x48
};

const char* FUN_141b41fe0(void* key);
void FUN_141359110(Context_141406570* ctx, const char* text, void* self, int arg, int severity);

class Owner_141406570
{
public:
    bool FUN_141406570(int arg, Context_141406570* ctx, void* key);
};

bool Owner_141406570::FUN_141406570(int arg, Context_141406570* ctx, void* key)
{
    char buffer[0x400];
    bool result = false;
    if (!ctx->source.V21(key, &result))
    {
        FormatTextBuffer(buffer, sizeof(buffer), DAT_142da8308, FUN_141b41fe0(key));
        FUN_141359110(ctx, buffer, this, arg, 2);
    }
    return result;
}
}   // namespace f4m_141406570

// @f4 0x141406620
namespace f4m_141406620 {
int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();

	volatile long m_uiRefCount;
};

template <class Event> class BSTEventSink
{
public:
	virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
struct BGSInventoryListEventEvent;

// src: modding community (virtual function order)
class IAnimationGraphManagerHolder
{
public:
	virtual ~IAnimationGraphManagerHolder();
	virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl(bool abActive);
	virtual bool GetAnimationGraphManagerImpl(void* arManager) const;
	virtual bool SetAnimationGraphManagerImpl(const void* arManager);
	virtual bool PopulateGraphNodesToTarget(void* arNodes) const;
	virtual bool ConstructAnimationGraph(void* arGraph);
	virtual bool InitializeAnimationGraphVariables(const void* arGraph) const;
	virtual bool SetupAnimEventSinks(const void* arGraph);
	virtual void DestroyAnimationGraph();
	virtual void* GetAnimationGraphManagerLock() const;
	virtual void PostChangeAnimationManager(const void* arOldGraph, const void* arNewGraph);
	virtual bool ShouldUpdateAnimation();
	virtual uint32_t GetGraphVariableCacheSize() const;
	virtual bool GetGraphVariableFloatByID(uint32_t auiVariableID, float& arValue) const;
	virtual bool GetGraphVariableBoolByID(uint32_t auiVariableID, bool& arValue) const;
	virtual bool GetGraphVariableIntByID(uint32_t auiVariableID, int& arValue) const;
	virtual bool GetGraphVariableFloat(const BSFixedString& arVariable, float& arValue) const;
	virtual bool GetGraphVariableBool(const BSFixedString& arVariable, bool& arValue) const;
	virtual bool GetGraphVariableInt(const BSFixedString& arVariable, int& arValue) const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEventEvent>,
                      public IAnimationGraphManagerHolder
{
};

namespace BSScript
{
	class IVirtualMachine;

	class ErrorLogger
	{
	public:
		enum Severity
		{
			kInfo,
			kWarning,
			kError,
			kFatal
		};
	};
}

namespace GameScript
{
	void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
	                  BSScript::ErrorLogger::Severity aeSeverity);

	// src: PC_PDB_2019 0x141406620
	int mem_ObjectReference_GetAnimationVariableInt(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
	                                                const BSFixedString& arg1)
	{
		int iret = 0;
		if (!apSelf->GetGraphVariableInt(arg1, iret))
		{
			char smessageBuffer[1024];
			FormatTextBuffer(smessageBuffer, sizeof(smessageBuffer), "cannot fetch variable named %s of type int, returning 0",
			                 arg1.QString());
			LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
		}
		return iret;
	}
}
}   // namespace f4m_141406620

// @f4 0x1414066d0
namespace f4m_1414066d0 {
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

class TESForm;

// Value lookup interface; slot 19 reads a form's value.
class ValueProvider
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual bool GetValue(TESForm* form, float* value);
};

// Object that owns a value provider at 0x48 and reports errors.
struct ValueOwner
{
    uint8_t pad00[0x48];
    ValueProvider provider;  // 0x48
};

struct ErrorSource;

extern const char DAT_142da8380[];

const char* FUN_141b41fe0(TESForm* form);
void FUN_141359110(ValueOwner* owner, const char* message, ErrorSource* source, uint32_t line, int severity);

// Reads a form's value from the owner, reporting an error naming the form when it has none.
float FUN_1414066d0(ErrorSource* source, uint32_t line, ValueOwner* owner, TESForm* form)
{
    float value = 0.0f;
    if (!owner->provider.GetValue(form, &value))
    {
        char message[1024];
        FormatTextBuffer(message, sizeof(message), DAT_142da8380, FUN_141b41fe0(form));
        FUN_141359110(owner, message, source, line, 2);
    }
    return value;
}
}   // namespace f4m_1414066d0

// @f4 0x141406780
namespace f4m_141406780 {
struct Sub {
    uint8_t unk00[0xE0];
    void* pE0;
    uint8_t unkE8[0x18];
    void* p100;
};

struct Arg3 {
    Sub* sub;
    void* p08;
    uint16_t w10;
};

extern void* FUN_14008f820(void* p100);
extern void FUN_14141f7b0(void* p8, uint16_t w10, void** outPtr);

// src: reasoned from disassembly
void* FUN_141406780(int a1, int a2, Arg3* arg3) {
    Sub* b = arg3->sub;
    void* res = 0;
    if (b) {
        res = FUN_14008f820(b->p100);
        if (res) {
            return res;
        }
        return b->pE0;
    }
    void* tmp = &res;
    FUN_14141f7b0(arg3->p08, arg3->w10, &tmp);
    return res;
}
}   // namespace f4m_141406780

// @f4 0x141406800
namespace f4m_141406800 {
char* FUN_14008f820(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141406800(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result2 = FUN_14008f820(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>(value3) = result2;
    char* value4 = *reinterpret_cast<char**>(arg0);
    char* value5 = *reinterpret_cast<char**>(value4);
    if (value5 == 0) {
        char* value6 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(value4) = value6;
    }
}
}   // namespace f4m_141406800

// @f4 0x1414068e0
namespace f4m_1414068e0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14013c5b0(void*, void*, void*);

void FUN_1414068e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14013c5b0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414068e0

// @f4 0x1414069a0
namespace f4m_1414069a0 {
// The lookup handle passed in by the caller.
struct LookupHandle {
    void*       entry;      // +0x00
    void*       table;      // +0x08
    uint16_t    index;      // +0x10
};

// The resolved object's descriptor byte at +0x1a identifies its kind (14 = expected).
struct ResolvedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t  unk14, unk15, unk16, unk17, unk18, unk19;
    uint8_t  kind;
};

void* FUN_14008afa0(void* p);
void FUN_14141f5a0(void* table, uint16_t index, void**** out);

void* FUN_1414069a0(void* unusedA, void* unusedB, LookupHandle* handle)
{
    void* result = nullptr;
    void** slot = &result;
    void*** holder;

    if (handle->entry != nullptr)
    {
        void* obj = FUN_14008afa0(*(void**)((char*)handle->entry + 0x100));
        if (obj != nullptr && ((ResolvedObject*)obj)->kind == 14)
            *slot = obj;
    }
    else
    {
        holder = &slot;
        FUN_14141f5a0(handle->table, handle->index, &holder);
    }

    return result;
}
}   // namespace f4m_1414069a0

// @f4 0x141406a30
namespace f4m_141406a30 {
char* FUN_14008afa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141406a30(char* arg0, char* arg1)
{
    char* result1 = FUN_14008afa0(arg1);
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 0xE) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = result1;
        }
    }
}
}   // namespace f4m_141406a30

// @f4 0x141406bb0
namespace f4m_141406bb0 {
// A record read by the comparison; the scalar of interest lives at +8.
struct ValueRecord {
    uint64_t unk00;
    float value;
};

// The small block each query fills in.
struct QueryResult {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

// Two output blocks kept together in one local object.
struct QueryPair {
    QueryResult first;
    QueryResult second;
};

// Table of query entries.  The two used slots are at +0x498 and +0x4a0.
typedef ValueRecord* (*QueryFn)(void* self, QueryResult* out);

struct QueryTable {
    QueryFn entries[149];
};

struct QueryObject {
    QueryTable* table;
};

// Difference between the values returned by the object's two queries.
// src: reasoned name (two vtable slots and a float subtraction)
float FUN_141406bb0(int index, int flags, QueryObject* object) {
    QueryPair pair;
    ValueRecord* a = object->table->entries[148](object, &pair.first);
    ValueRecord* b = object->table->entries[147](object, &pair.second);
    return a->value - b->value;
}
}   // namespace f4m_141406bb0

// @f4 0x141406c00
namespace f4m_141406c00 {
void FUN_1413fb700(void*, void*, int, void*, uint32_t);

void FUN_141406c00(void* object, uint32_t value, void* object2, void* object3)
{
    FUN_1413fb700(object2, object3, 0, object, value);
}
}   // namespace f4m_141406c00

// @f4 0x141406c30
namespace f4m_141406c30 {
void FUN_1413fb700(void*, void*, bool, void*, uint32_t);

void FUN_141406c30(void* object, uint32_t value, void* object2, void* object3)
{
    FUN_1413fb700(object2, object3, true, object, value);
}
}   // namespace f4m_141406c30

// @f4 0x141406c60
namespace f4m_141406c60 {
struct Record_141406c60
{
    unsigned char unknown[8];
    unsigned __int64 value;
};

unsigned __int64 FUN_141406c60(void*, void*, const Record_141406c60* self)
{
    return self->value;
}
}   // namespace f4m_141406c60

// @f4 0x141406c70
namespace f4m_141406c70 {
char* FUN_14047fee0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141406c70(char* arg0, char* arg1, char* arg2)
{
    char* result1 = FUN_14047fee0(arg2);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>((result1 + 0x8));
        return value2;
    }
    return result1;
}
}   // namespace f4m_141406c70

// @f4 0x141406ca0
namespace f4m_141406ca0 {
struct Scratch {
    uint8_t unknown000[0xc];
};

struct Result {
    uint8_t unknown000[4];
    float unknown004;
};

struct Object {
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;
    virtual void unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void unknown198() = 0;
    virtual void unknown1a0() = 0;
    virtual void unknown1a8() = 0;
    virtual void unknown1b0() = 0;
    virtual void unknown1b8() = 0;
    virtual void unknown1c0() = 0;
    virtual void unknown1c8() = 0;
    virtual void unknown1d0() = 0;
    virtual void unknown1d8() = 0;
    virtual void unknown1e0() = 0;
    virtual void unknown1e8() = 0;
    virtual void unknown1f0() = 0;
    virtual void unknown1f8() = 0;
    virtual void unknown200() = 0;
    virtual void unknown208() = 0;
    virtual void unknown210() = 0;
    virtual void unknown218() = 0;
    virtual void unknown220() = 0;
    virtual void unknown228() = 0;
    virtual void unknown230() = 0;
    virtual void unknown238() = 0;
    virtual void unknown240() = 0;
    virtual void unknown248() = 0;
    virtual void unknown250() = 0;
    virtual void unknown258() = 0;
    virtual void unknown260() = 0;
    virtual void unknown268() = 0;
    virtual void unknown270() = 0;
    virtual void unknown278() = 0;
    virtual void unknown280() = 0;
    virtual void unknown288() = 0;
    virtual void unknown290() = 0;
    virtual void unknown298() = 0;
    virtual void unknown2a0() = 0;
    virtual void unknown2a8() = 0;
    virtual void unknown2b0() = 0;
    virtual void unknown2b8() = 0;
    virtual void unknown2c0() = 0;
    virtual void unknown2c8() = 0;
    virtual void unknown2d0() = 0;
    virtual void unknown2d8() = 0;
    virtual void unknown2e0() = 0;
    virtual void unknown2e8() = 0;
    virtual void unknown2f0() = 0;
    virtual void unknown2f8() = 0;
    virtual void unknown300() = 0;
    virtual void unknown308() = 0;
    virtual void unknown310() = 0;
    virtual void unknown318() = 0;
    virtual void unknown320() = 0;
    virtual void unknown328() = 0;
    virtual void unknown330() = 0;
    virtual void unknown338() = 0;
    virtual void unknown340() = 0;
    virtual void unknown348() = 0;
    virtual void unknown350() = 0;
    virtual void unknown358() = 0;
    virtual void unknown360() = 0;
    virtual void unknown368() = 0;
    virtual void unknown370() = 0;
    virtual void unknown378() = 0;
    virtual void unknown380() = 0;
    virtual void unknown388() = 0;
    virtual void unknown390() = 0;
    virtual void unknown398() = 0;
    virtual void unknown3a0() = 0;
    virtual void unknown3a8() = 0;
    virtual void unknown3b0() = 0;
    virtual void unknown3b8() = 0;
    virtual void unknown3c0() = 0;
    virtual void unknown3c8() = 0;
    virtual void unknown3d0() = 0;
    virtual void unknown3d8() = 0;
    virtual void unknown3e0() = 0;
    virtual void unknown3e8() = 0;
    virtual void unknown3f0() = 0;
    virtual void unknown3f8() = 0;
    virtual void unknown400() = 0;
    virtual void unknown408() = 0;
    virtual void unknown410() = 0;
    virtual void unknown418() = 0;
    virtual void unknown420() = 0;
    virtual void unknown428() = 0;
    virtual void unknown430() = 0;
    virtual void unknown438() = 0;
    virtual void unknown440() = 0;
    virtual void unknown448() = 0;
    virtual void unknown450() = 0;
    virtual void unknown458() = 0;
    virtual void unknown460() = 0;
    virtual void unknown468() = 0;
    virtual void unknown470() = 0;
    virtual void unknown478() = 0;
    virtual void unknown480() = 0;
    virtual void unknown488() = 0;
    virtual void unknown490() = 0;
    virtual Result* unknown498(Scratch* scratch) = 0;
    virtual Result* unknown4a0(Scratch* scratch) = 0;
};

float FUN_141406ca0(void* context, void* value, Object* object)
{
    Scratch scratch[2];
    Result* first = object->unknown4a0(&scratch[0]);
    Result* second = object->unknown498(&scratch[1]);
    return first->unknown004 - second->unknown004;
}
}   // namespace f4m_141406ca0

// @f4 0x141406ef0
namespace f4m_141406ef0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_142da8020[];

extern "C" void* FUN_141406ef0(uint32_t** self, void* out)
{
    char buffer[0x400];
    uint32_t value = **self;
    FUN_1400431d0(buffer, 0x400, DAT_142da8020, 0x80, value);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_141406ef0

// @f4 0x141406f40
namespace f4m_141406f40 {
struct Result_141406f40 {
    uint64_t unk00;   
    void* unk08;      
};

struct ResultPrefix_141406f40 {
    uint32_t unk00;   
};

struct Object_141406f40 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
};

struct BaseArray_141406f40 {
    uint32_t size;   
};

struct Source_141406f40 {
    uint8_t unk00[0x100];   
    void* unk100;           
};

struct CallArgs_141406f40 {
    void** argSlot;          
    Object_141406f40* array;  
};

struct Locals_141406f40 {
    CallArgs_141406f40 args;      
    Object_141406f40 array;        
    BaseArray_141406f40 base;     
};

void FUN_141b10d00(BaseArray_141406f40* base);
void FUN_141b10fc0(BaseArray_141406f40* base);
void FUN_14141e210(void* source, CallArgs_141406f40* args);
void FUN_14141ff50(Result_141406f40* result, Object_141406f40* array, void* arg2);
void FUN_141b114b0(Object_141406f40* array);

Result_141406f40* FUN_141406f40(Result_141406f40* result, void* arg2, void* arg3, Source_141406f40* source, void* arg5)
{
    Locals_141406f40 locals;
    locals.array.unk00 = 0;
    locals.array.unk08 = 0;
    locals.array.unk10 = 0;

    FUN_141b10d00(&locals.base);

    void* sourcePtr = source->unk100;
    locals.args.argSlot = &arg5;
    locals.args.array = &locals.array;
    FUN_14141e210(sourcePtr, &locals.args);

    result->unk00 = 0;
    ((ResultPrefix_141406f40*)result)->unk00 = 0;
    (&result->unk08)[0] = 0;

    FUN_14141ff50(result, &locals.array, arg2);

    if (locals.array.unk08 != 0) {
        FUN_141b114b0(&locals.array);
        locals.base.size = 0;
    }
    FUN_141b10fc0(&locals.base);

    return result;
}
}   // namespace f4m_141406f40
