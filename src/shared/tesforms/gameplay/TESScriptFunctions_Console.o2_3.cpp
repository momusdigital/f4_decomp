// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>
#include <xutility>
#include "MemoryManager.h"
#include <atomic>
#include "BSFixedString.h"
#include <functional>
#include <vector>
#include <string.h>
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/RefCounted.h"
#include "types/CombatController.h"
#include "types/UI.h"
#include "enums/BSContainer.h"

// @f4 0x1405516e0  bscore/BSTArray.inl:1286
namespace ns_BSTArrayInternal_SwapItems_Swap_BSPointerHandle {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};

void BSTArrayInternal_SwapItems_Swap_BSPointerHandle(Object* apItem1, Arg1* apItem2)
{
	unsigned __int64 v0 = apItem1->u0;
	unsigned __int64 v1 = apItem2->u0;
	apItem1->u0 = v1;
	apItem2->u0 = v0;
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_BSPointerHandle

// @f4 0x1405516f0  bscore/BSTArray.inl:1286
namespace ns_BSTArrayInternal_SwapItems_BSFixedString_8_Swap {
struct Arg1;
struct BSFixedString;

struct Arg1
{
	unsigned __int64 u0;
};

struct BSFixedString
{
	unsigned __int64 pData;
};

void BSTArrayInternal_SwapItems_BSFixedString_8_Swap(BSFixedString* apItem1, Arg1* apItem2)
{
	unsigned __int64 v0 = apItem1->pData;
	unsigned __int64 v1 = apItem2->u0;
	apItem1->pData = v1;
	apItem2->u0 = v0;
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSFixedString_8_Swap

// @f4 0x140551700  bsscript/BSScriptVariable.h:267
namespace ns_BSScript_Variable_Swap {
namespace BSScript {
class TypeInfo { public: unsigned __int64 type; };
class Variable { public: TypeInfo VarType; unsigned __int64 uiValue; void Swap(Variable& other); };
// src: PC_PDB_2019 0x140551700
void Variable::Swap(Variable& arOther) {
 std::swap(arOther.VarType,VarType);
 std::swap(arOther.uiValue,uiValue);
}
}
}   // namespace ns_BSScript_Variable_Swap

// @f4 0x140551720  game/ai/combat/CombatController.h:97

extern uint8_t CombatController_bProcessCombat;

bool CombatController::ToggleCombatAI()
{
    bool result = CombatController_bProcessCombat == 0;
    CombatController_bProcessCombat = result;
    return result;
}


// @f4 0x140551740  game/ai/combat/CombatDebugManager.h:420
namespace ns_CombatDebugManager_ToggleDebug {
// Does nothing (an empty override or callback).
void CombatDebugManager_ToggleDebug()
{
}
}   // namespace ns_CombatDebugManager_ToggleDebug

// @f4 0x140551750  bsmenu/UI.h:207
namespace ns_UI_ToggleMenuSystemVisible {
void UI_ToggleMenuSystemVisible(UI* self)
{
    const uint8_t value1 = self->bMenuSystemVisible;
    self->bMenuSystemVisible = static_cast<uint8_t>(value1 == 0);
}
}   // namespace ns_UI_ToggleMenuSystemVisible

// @f4 0x140551770  bsshader/BSShaderAccumulator.h:177
extern bool BSShaderAccumulator_bShowRefractionDebugTexture;

// src: reasoned - toggles the global Boolean setting.
void ToggleGlobalSetting()
{
    BSShaderAccumulator_bShowRefractionDebugTexture = !BSShaderAccumulator_bShowRefractionDebugTexture;
}

// @f4 0x140551780  bsshader/ShadowSceneNode.h:422
void ShadowSceneNode_ToggleWireframe(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x226);
    *reinterpret_cast<uint8_t*>(self + 0x227) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x226) = static_cast<uint8_t>(value1 == 0);
}

// @f4 0x1405517a0  shared/sky/Atmosphere.h:63
// Stand-in for the owner class until include/ defines it.
struct Atmosphere {
    uint8_t unknown0[48];
    bool bUpdateFogDistance;
    void UpdateFogDistance(bool value);
};

// Stores the incoming value into the object's field.
void Atmosphere::UpdateFogDistance(bool value) { bUpdateFogDistance = value; }

// @f4 0x1405517b0  bsresource/bsresourceentryqueue.h:241
namespace ns_BSResource_EntryBucketQueue_UpdateStep {
struct Object
{
    uint8_t unknown000[0x600];
    long unknown600;
};

uint32_t BSResource_EntryBucketQueue_UpdateStep(Object* object)
{
    long oldValue;
    do
    {
        oldValue = object->unknown600;
    } while (_InterlockedCompareExchange(&object->unknown600, (oldValue + 1) & 0x3f, oldValue) != oldValue);
    return oldValue;
}
}   // namespace ns_BSResource_EntryBucketQueue_UpdateStep

// @f4 0x1405517e0  bscore/bsstring.h:779
namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_VSPrintF {
struct BSString {
    uint8_t inlineBuf[0x200];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int BSString::Format(char* apFormat, va_list aList) {
    char pstring[0x1000];
    if (strlen(apFormat) > 0x1000) {
        apFormat[0xfff] = '\0';
    }
    int r = vsprintf_s(pstring, 0x1000, apFormat, aList);
    size_t slen = strlen(pstring);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x200;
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
            if (pstring + slen > data && data + dstSize > pstring) {
                memmove_s(data, dstSize, pstring, slen);
            } else {
                memcpy_s(data, dstSize, pstring, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x140551910  bscore/bsstring.h:779
namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_VSPrintF {
struct BSString {
    uint8_t inlineBuf[0x400];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int BSString::Format(char* apFormat, va_list aList) {
    char pstring[0x1000];
    if (strlen(apFormat) > 0x1000) {
        apFormat[0xfff] = '\0';
    }
    int r = vsprintf_s(pstring, 0x1000, apFormat, aList);
    size_t slen = strlen(pstring);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x400;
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
            if (pstring + slen > data && data + dstSize > pstring) {
                memmove_s(data, dstSize, pstring, slen);
            } else {
                memcpy_s(data, dstSize, pstring, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x140551a40  bsmain/Setting.h:448
namespace ns_SettingCollection_Setting_WriteSettingsToFile_char {
struct NamedObject {
    virtual void Slot0();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual void ReadSetting();
    virtual bool Begin(bool flag);
    virtual void End();
    virtual void ReadSettingsFromProfile();
    virtual bool Run();

    char name[0x104];
};

bool SettingCollection_Setting_WriteSettingsToFile(NamedObject* self, const char* apFileName) {
    if (apFileName) {
        if (apFileName != self->name)
            strcpy_s(self->name, 0x104, apFileName);
    } else {
        self->name[0] = 0;
    }
    bool ok = self->Begin(true);
    if (ok) {
        ok = self->Run();
        self->End();
    }
    return ok;
}
}   // namespace ns_SettingCollection_Setting_WriteSettingsToFile_char

// @f4 0x140551ab8
namespace ns_std_basic_ostream_char_std_char_traits_char_Add_vtordisp2_TESScriptFunctions_Console {
// The stream classes the run-time library supplies, laid out the way the executable uses them (the layout is the one
// the constructor of the string stream at 0x140549340 stores its tables at).
namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58
    };

    // a stream buffer
    template <class E>
    class basic_streambuf
    {
    public:
        basic_streambuf()
        {
        }

        virtual ~basic_streambuf();

        E* _Gfirst;      // 0x08
        E* _Pfirst;      // 0x10
        E** _IGfirst;    // 0x18
        E** _IPfirst;    // 0x20
        E* _Gnext;       // 0x28
        E* _Pnext;       // 0x30
        E** _IGnext;     // 0x38
        E** _IPnext;     // 0x40
        int _Gcount;     // 0x48
        int _Pcount;     // 0x4c
        int* _IGcount;   // 0x50
        int* _IPcount;   // 0x58
        void* _Plocale;  // 0x60
    };

    // the input half of a stream pair: it replaces the first of the two shared helpers
    template <class E, class T>
    class basic_istream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        __declspec(dllimport) virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    // the output half of a stream pair: it replaces the second of the two shared helpers
    template <class E, class T>
    class basic_ostream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        __declspec(dllimport) virtual void _Add_vtordisp2();
    };

    // the stream buffer as the library's stream pair sees it
    namespace imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z
    {
        struct streambuf;
    }

    // each half of a pair overrides a different helper of the shared state, so the pair inherits both by dominance
#pragma warning(push)
#pragma warning(disable: 4250)

    // a stream that reads and writes; its constructor is the library's
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z::streambuf* _Strbuf);

        virtual ~basic_iostream();
    };

    // a stream buffer that keeps its characters in a string of its own
    template <class E>
    class basic_stringbuf : public basic_streambuf<E>
    {
    public:
        basic_stringbuf(int)
        {
        }

        virtual ~basic_stringbuf();

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // a stream over a string of its own; its table for the shared state holds the input half's and the output half's
    // helper, each reached from the shared state by a compiler-written entry (0x140551aa4 and 0x140551ab8)
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();

        basic_stringbuf<E> _Stringbuffer;   // 0x18
    };

#pragma warning(pop)
}

// The table of the string stream is built where its constructor is used.
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int);
}   // namespace ns_std_basic_ostream_char_std_char_traits_char_Add_vtordisp2_TESScriptFunctions_Console

// @f4 0x140551ad0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSScrapArray {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_fun_BSScrapArray[];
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
	void* f0;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_fun_BSScrapArray), kCallable(a) {}
};

void* std_Func_impl_Copy_Callable_fun_BSScrapArray(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSScrapArray

// @f4 0x140551b50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_13e98d26 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_13e98d26;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_13e98d26), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_13e98d26

// @f4 0x140551bc0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2d6b8ee0 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2d6b8ee0;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2d6b8ee0;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2d6b8ee0

// @f4 0x140551c60  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_3265f8f8 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&> for this lambda
extern const void* const std_Func_impl_vftable_lambda_3265f8f8;

// The stored function object: the vtable followed by the lambda's capture.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

struct ScriptArrayCallbackImpl {
    const void* vtable;
    void* capture;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, ...>::_Copy): copies the stored lambda
// into the given storage, or into a block from the thread's scrap heap
ScriptArrayCallbackImpl* std_Func_impl_Copy_lambda_3265f8f8(const ScriptArrayCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl* copy = static_cast<ScriptArrayCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3265f8f8;
        copy->capture = impl->capture;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_3265f8f8

// @f4 0x140551ce0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_37beb9fc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_37beb9fc;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_37beb9fc), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_37beb9fc

// @f4 0x140551d50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_48efb91e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_48efb91e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_48efb91e), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_48efb91e

// @f4 0x140551dc0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_4ebcbf81 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4ebcbf81;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4ebcbf81;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_4ebcbf81

// @f4 0x140551e60  VC/functional:239
namespace ns_std_Func_impl_Copy_Interface3D {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_Interface3D[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct RenderCallback
{
    const void* dispatch;
    uint8_t callable;
    uint8_t allocator;

    RenderCallback* std_Func_impl_Copy_Interface3D(void* destination) const;
};

RenderCallback* RenderCallback::std_Func_impl_Copy_Interface3D(void* _Where) const
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RenderCallback), 0, false);
        if (!_Where)
            std::_Xbad_alloc();
    }
    RenderCallback* copy = static_cast<RenderCallback*>(_Where);
    copy->dispatch = std_Func_impl_vftable_Interface3D;
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_Interface3D

// @f4 0x140551ec0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_8011a55e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_8011a55e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_8011a55e), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_8011a55e

// @f4 0x140551f30  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_80b87164 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_80b87164;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_80b87164), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_80b87164

// @f4 0x140551fa0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_8698aa50 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_8698aa50[];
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
	void* f0;
	void* f8;
	void* f10;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_8698aa50), kCallable(a) {}
};

void* std_Func_impl_Copy_lambda_8698aa50(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_8698aa50

// @f4 0x140552030  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_9ef11ac1 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_9ef11ac1;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_9ef11ac1), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_9ef11ac1

// @f4 0x1405520a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a268fc89 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult,
// unsigned int, float> for this capture-less lambda
extern const void* const std_Func_impl_vftable_lambda_a268fc89;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

struct ForEachResultCallbackImpl {
    const void* vtable;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult, ...>::_Copy):
// copies the stored lambda into the given storage, or into a block from the thread's scrap heap
ForEachResultCallbackImpl* std_Func_impl_Copy_lambda_a268fc89(const ForEachResultCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ForEachResultCallbackImpl* copy = static_cast<ForEachResultCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ForEachResultCallbackImpl*>(allocator.allocate(sizeof(ForEachResultCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_a268fc89;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a268fc89

// @f4 0x140552110  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_b0b33eca {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_b0b33eca;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33eca
{
};

struct Lambdab0b33ecaFuncImpl
{
    template <class Other>
    Lambdab0b33ecaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_b0b33eca), callee(func), allocator(al)
    {
    }
    Lambdab0b33ecaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdab0b33eca callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdab0b33ecaFuncImpl* Lambdab0b33ecaFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdab0b33ecaFuncImpl(callee);
    return static_cast<Lambdab0b33ecaFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_b0b33eca

// @f4 0x140552180  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ba9be308 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ba9be308;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ba9be308;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ba9be308

// @f4 0x140552220  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_bddc1f6b {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_bddc1f6b;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_bddc1f6b(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_bddc1f6b(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_bddc1f6b;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_bddc1f6b

// @f4 0x1405522a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_beab7441 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_beab7441;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_beab7441), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_beab7441

// @f4 0x140552310  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_d628282d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_d628282d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_d628282d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_d628282d

// @f4 0x1405523b0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_de5fa4cf {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_de5fa4cf;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_de5fa4cf;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_de5fa4cf

// @f4 0x140552440  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_e6a7dd07 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_e6a7dd07;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_e6a7dd07;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_e6a7dd07

// @f4 0x1405524e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_eea0087e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 0: _Copy (VS2012 <functional>: clone into the
// given storage or a fresh thread scrap heap block).

extern const void* std_Func_impl_vftable_lambda_eea0087e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachLambda
{
};

struct ForEachLambdaFuncImpl
{
    template <class Other>
    ForEachLambdaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_eea0087e), callee(func), allocator(al)
    {
    }
    ForEachLambdaFuncImpl* _Copy(void* where);

    const void* vftable;
    ForEachLambda callee;
    BSTThreadScrapSTLAllocator allocator;
};

ForEachLambdaFuncImpl* ForEachLambdaFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) ForEachLambdaFuncImpl(callee);
    return static_cast<ForEachLambdaFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_eea0087e

// @f4 0x140552550  VC/functional:239
namespace ns_std_Func_impl_Copy_SetPapyrusVarFunctor {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 0: _Copy (clone into the given storage or a
// thread scrap heap block).

extern const void* std_Func_impl_vftable_SetPapyrusVarFunctor;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* rhs) throw();   // BSFixedString copy constructor

struct BSIntrusiveRefCounted
{
    void* vtable;
    volatile long refCount;
};

struct ObjectPtr
{
    ObjectPtr(const ObjectPtr& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    BSIntrusiveRefCounted* ptr;
};

struct BSFixedString
{
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_2(this, &rhs); }
    const char* data;
};

struct SetPapyrusVarFunctor
{
    ObjectPtr object;
    BSFixedString name;
    void* value;
};

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x28, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SetPapyrusVarFunctorFuncImpl
{
    template <class Other>
    SetPapyrusVarFunctorFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_SetPapyrusVarFunctor), callee(func), allocator(al)
    {
    }
    SetPapyrusVarFunctorFuncImpl* _Copy(void* where);

    const void* vftable;
    SetPapyrusVarFunctor callee;
    BSTThreadScrapSTLAllocator allocator;
};

SetPapyrusVarFunctorFuncImpl* SetPapyrusVarFunctorFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) SetPapyrusVarFunctorFuncImpl(callee);
    return static_cast<SetPapyrusVarFunctorFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_SetPapyrusVarFunctor

// @f4 0x140552630  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSScrapArray {
// src: RTTI. std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ScrapArrayFuncImpl
{
    virtual ScrapArrayFuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayFuncImpl() {}

    bool (*callee)(void* array);
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSScrapArray

// @f4 0x140552690  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_13e98d26 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambdaFuncImpl
{
    virtual ForEachUIntFloatLambdaFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambdaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambdaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambdaFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_13e98d26

// @f4 0x1405526f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2d6b8ee0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2d6b8ee0...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachObjectLambda2d6bFuncImpl
{
    virtual ForEachObjectLambda2d6bFuncImpl* _Copy(void* where) = 0;
    virtual ForEachObjectLambda2d6bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachObjectLambda2d6bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachObjectLambda2d6bFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2d6b8ee0

// @f4 0x140552750  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_3265f8f8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3265f8f8...>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ScrapArrayLambda3265FuncImpl
{
    virtual ScrapArrayLambda3265FuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayLambda3265FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayLambda3265FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayLambda3265FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_3265f8f8

// @f4 0x1405527b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_37beb9fc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambda37beFuncImpl
{
    virtual ForEachUIntFloatLambda37beFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda37beFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda37beFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda37beFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_37beb9fc

// @f4 0x140552810  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_48efb91e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambda48efFuncImpl
{
    virtual ForEachUIntFloatLambda48efFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda48efFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda48efFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda48efFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_48efb91e

// @f4 0x140552870  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_4ebcbf81 {
struct MemoryManager;
struct ThreadScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScrapHeap* heap, void* storage);

struct ScriptVisitor
{
    typedef void (*DestroyCallback)(ScriptVisitor*, uint32_t);
    static const size_t destroySlot = 5;
    const DestroyCallback* dispatch;

    void std_Func_impl_Delete_this_lambda_4ebcbf81(bool releaseStorage);
};

void ScriptVisitor::std_Func_impl_Delete_this_lambda_4ebcbf81(bool _Deallocate)
{
    dispatch[destroySlot](this, 0);
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ThreadScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, this);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_4ebcbf81

// @f4 0x1405528d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Interface3D {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_541a261e...>, std::allocator<std::function<void
// (Interface3D::Renderer*)>>, void, Interface3D::Renderer*>, virtual slot 4: _Delete_this (VS2012 <functional>:
// destroy through the virtual destructor, then free the block through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct RendererLambda541aFuncImpl
{
    virtual RendererLambda541aFuncImpl* _Copy(void* where) = 0;
    virtual RendererLambda541aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(void* renderer) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RendererLambda541aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void RendererLambda541aFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Interface3D

// @f4 0x140552930  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_8011a55e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55eFuncImpl
{
    virtual Lambda8011a55eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8011a55eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8011a55eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8011a55eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_8011a55e

// @f4 0x140552990  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_80b87164 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164FuncImpl
{
    virtual Lambda80b87164FuncImpl* _Copy(void* where) = 0;
    virtual Lambda80b87164FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80b87164FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80b87164FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_80b87164

// @f4 0x1405529f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_8698aa50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8698aa50...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8698aa50FuncImpl
{
    virtual Lambda8698aa50FuncImpl* _Copy(void* where) = 0;
    virtual Lambda8698aa50FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8698aa50FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8698aa50FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_8698aa50

// @f4 0x140552a50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_9ef11ac1 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1FuncImpl
{
    virtual Lambda9ef11ac1FuncImpl* _Copy(void* where) = 0;
    virtual Lambda9ef11ac1FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda9ef11ac1FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda9ef11ac1FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_9ef11ac1

// @f4 0x140552ab0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a268fc89 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa268fc89FuncImpl
{
    virtual Lambdaa268fc89FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa268fc89FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa268fc89FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa268fc89FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a268fc89

// @f4 0x140552b10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_b0b33eca {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33ecaFuncImpl
{
    virtual Lambdab0b33ecaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab0b33ecaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab0b33ecaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab0b33ecaFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b0b33eca

// @f4 0x140552b70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ba9be308 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba9be308...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaba9be308FuncImpl
{
    virtual Lambdaba9be308FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba9be308FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba9be308FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba9be308FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ba9be308

// @f4 0x140552bd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_bddc1f6b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_bddc1f6b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdabddc1f6bFuncImpl
{
    virtual Lambdabddc1f6bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdabddc1f6bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabddc1f6bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdabddc1f6bFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_bddc1f6b

// @f4 0x140552c30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_beab7441 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441FuncImpl
{
    virtual Lambdabeab7441FuncImpl* _Copy(void* where) = 0;
    virtual Lambdabeab7441FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabeab7441FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdabeab7441FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_beab7441

// @f4 0x140552c90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_d628282d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d628282d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad628282dFuncImpl
{
    virtual Lambdad628282dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad628282dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad628282dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad628282dFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d628282d

// @f4 0x140552cf0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_de5fa4cf {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_de5fa4cf...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdade5fa4cfFuncImpl
{
    virtual Lambdade5fa4cfFuncImpl* _Copy(void* where) = 0;
    virtual Lambdade5fa4cfFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdade5fa4cfFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdade5fa4cfFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_de5fa4cf

// @f4 0x140552d50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_e6a7dd07 {
struct ManagedObject
{
    virtual ~ManagedObject();
    virtual void Update();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Destroy(uint32_t flags);
};

struct ObjectHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ObjectHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ObjectHeap* heap, ManagedObject* object);

void std_Func_impl_Delete_this_lambda_e6a7dd07(ManagedObject* object, bool _Deallocate)
{
    object->Destroy(0);
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_e6a7dd07

// @f4 0x140552db0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_eea0087e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeea0087eFuncImpl
{
    virtual Lambdaeea0087eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeea0087eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeea0087eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeea0087eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_eea0087e

// @f4 0x140552e10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_SetPapyrusVarFunctor {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSFixedString
{
    BSFixedString() : state(0) {}
    BSFixedString(const BSFixedString&) {}
    ~BSFixedString() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SetPapyrusVarFunctorFuncImpl
{
    virtual SetPapyrusVarFunctorFuncImpl* _Copy(void* where) = 0;
    virtual SetPapyrusVarFunctorFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SetPapyrusVarFunctorFuncImpl() {}

    void* callee;
    BSFixedString allocator;
};

void SetPapyrusVarFunctorFuncImpl::_Delete_this(bool _Deallocate)
{
    BSFixedString al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_SetPapyrusVarFunctor

// @f4 0x140552e70  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_fun_BSScrapArray {
// std::_Func_impl wrapping a plain function pointer.  src: RTTI (class key)
// The stored callable is a function pointer at offset 8, after the vtable pointer.
namespace BSScript {
class Variable;
}
template <class T>
class BSScrapArray;

class FuncImpl {
public:
    virtual bool std_Func_impl_Do_call_Callable_fun_BSScrapArray(BSScrapArray<BSScript::Variable>& arg);

    bool (*fn)(BSScrapArray<BSScript::Variable>&);
};

// Forwards the argument to the stored function pointer in tail position.
bool FuncImpl::std_Func_impl_Do_call_Callable_fun_BSScrapArray(BSScrapArray<BSScript::Variable>& _V0)
{
    return fn(_V0);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_fun_BSScrapArray

// @f4 0x140552e80  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_13e98d26 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_13e98d26

// @f4 0x140552ec0  VC/functional:239
void TESScriptFunctions_Console_lambda_2d6b8ee0_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_2d6b8ee0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_2d6b8ee0_operator_call(rcx, rdx);
}

// @f4 0x140552f20  VC/functional:239
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, timerID, remaining);
    return 1;
}

// @f4 0x140552f60  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_48efb91e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_48efb91e

// @f4 0x140552fa0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_4ebcbf81 {
void TESScriptFunctions_Console_lambda_4ebcbf81_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_4ebcbf81(void* rcx, void* _V0)
{
    _V0 = *(void**)_V0;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_4ebcbf81_operator_call(rcx, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_4ebcbf81

// @f4 0x140552fb0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Interface3D {
class BSFixedString
{
public:
    const char* BSFixedString_QString();
};

struct Renderer
{
    unsigned char unknown000[0x4c];
    uint8_t bEnabled;
    unsigned char unknown04D[0x1bb];
    BSFixedString strName;
};

extern char str_empty[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* logger, const char* format, const char* name, const char* status);

void std_Func_impl_Do_call_Interface3D(void* context, Renderer* const& _V0)
{
    Renderer* node = _V0;
    BSFixedString* sub = &node->strName;
    uint8_t enabled = node->bEnabled;
    const char* name = sub->BSFixedString_QString();
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "   %s %s", name, enabled ? ": ENABLED" : str_empty);
}
}   // namespace ns_std_Func_impl_Do_call_Interface3D

// @f4 0x140553000  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_8011a55e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_8011a55e

// @f4 0x140553040  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_80b87164 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_80b87164

// @f4 0x140553080  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_8698aa50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TESScriptFunctions_Console_lambda_8698aa50_operator_call(void*);

void std_Func_impl_Do_call_lambda_8698aa50(Object* apArg1)
{
    TESScriptFunctions_Console_lambda_8698aa50_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_8698aa50

// @f4 0x140553090  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_9ef11ac1 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_9ef11ac1

// @f4 0x1405530d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a268fc89 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a268fc89

// @f4 0x140553110  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_b0b33eca {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b0b33eca

// @f4 0x140553150  VC/functional:239
void TESScriptFunctions_Console_lambda_ba9be308_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_ba9be308(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_ba9be308_operator_call(rcx, rdx);
}

// @f4 0x140553160  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_bddc1f6b {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void TESScriptFunctions_Console_lambda_bddc1f6b_operator_call(unsigned __int64, unsigned __int64, unsigned __int64);

void std_Func_impl_Do_call_lambda_bddc1f6b(unsigned __int64 auiArg0, Arg1* _V0, Arg2* _V1)
{
	TESScriptFunctions_Console_lambda_bddc1f6b_operator_call(auiArg0 + 8, _V0->u0, _V1->u0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_bddc1f6b

// @f4 0x140553170  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_beab7441 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_beab7441

// @f4 0x1405531b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_d628282d {
void TESScriptFunctions_Console_lambda_d628282d_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_d628282d(void* rcx, void* _V0)
{
    _V0 = *(void**)_V0;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_d628282d_operator_call(rcx, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_d628282d

// @f4 0x1405531c0  VC/functional:239
void TESScriptFunctions_Console_lambda_de5fa4cf_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_de5fa4cf(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_de5fa4cf_operator_call(rcx, rdx);
}

// @f4 0x1405531d0  VC/functional:239
void TESScriptFunctions_Console_lambda_e6a7dd07_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_e6a7dd07(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESScriptFunctions_Console_lambda_e6a7dd07_operator_call(rcx, rdx);
}

// @f4 0x1405531e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_eea0087e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_eea0087e

// @f4 0x140553220  VC/functional:239
namespace ns_std_Func_impl_Do_call_SetPapyrusVarFunctor {
void SetPapyrusVarFunctor_operator_call(void*, void*);

void std_Func_impl_Do_call_SetPapyrusVarFunctor(void* rcx, void* _V0)
{
    _V0 = *(void**)_V0;
    rcx = (void*)((uintptr_t)rcx + 8);
    SetPapyrusVarFunctor_operator_call(rcx, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_SetPapyrusVarFunctor

// @f4 0x140553230  VC/functional:514
namespace ns_std_Func_class_Empty_TESScriptFunctions_Console {
class NiRefObject {
public:
    bool std_Func_class_Empty_TESScriptFunctions_Console();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_TESScriptFunctions_Console()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_TESScriptFunctions_Console

// @f4 0x140553240  VC/xrefwrap:321
namespace ns_std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get {
// Returns the object itself.
void* std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get(void* self) { return self; }
}   // namespace ns_std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get

// @f4 0x140553250  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553260  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x140553270  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553280  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553290  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console

// @f4 0x1405532a0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x1405532b0  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console

// @f4 0x1405532c0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x1405532d0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x1405532e0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405532f0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553300  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553310  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console

// @f4 0x140553320  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x140553330  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553340  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553350  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553360  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553370  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console

// @f4 0x140553380  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x140553390  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x1405533a0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405533b0  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console

// @f4 0x1405533c0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x1405533d0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x1405533e0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405533f0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553400  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553410  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553420  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553430  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console

// @f4 0x140553440  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x140553450  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x140553460  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553470  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console

// @f4 0x140553480  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553490  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x1405534a0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }

// @f4 0x1405534b0  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console

// @f4 0x1405534c0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405534d0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console(void* self) { return self; }

// @f4 0x1405534e0  VC/xrefwrap:321
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405534f0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSScrapArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSScrapArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSScrapArray

// @f4 0x140553500  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_13e98d26 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_13e98d26(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_13e98d26

// @f4 0x140553510  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2d6b8ee0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2d6b8ee0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2d6b8ee0

// @f4 0x140553520  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_3265f8f8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_3265f8f8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_3265f8f8

// @f4 0x140553530  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_37beb9fc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_37beb9fc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_37beb9fc

// @f4 0x140553540  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_48efb91e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_48efb91e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_48efb91e

// @f4 0x140553550  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_4ebcbf81 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_4ebcbf81(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_4ebcbf81

// @f4 0x140553560  VC/functional:239
namespace ns_std_Func_impl_Get_Interface3D {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Interface3D(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Interface3D

// @f4 0x140553570  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_8011a55e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_8011a55e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_8011a55e

// @f4 0x140553580  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_80b87164 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_80b87164(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_80b87164

// @f4 0x140553590  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_8698aa50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_8698aa50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_8698aa50

// @f4 0x1405535a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_9ef11ac1 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_9ef11ac1(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_9ef11ac1

// @f4 0x1405535b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a268fc89 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a268fc89(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a268fc89

// @f4 0x1405535c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_b0b33eca {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b0b33eca(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b0b33eca

// @f4 0x1405535d0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ba9be308 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ba9be308(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ba9be308

// @f4 0x1405535e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_bddc1f6b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_bddc1f6b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_bddc1f6b

// @f4 0x1405535f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_beab7441 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_beab7441(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_beab7441

// @f4 0x140553600  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_d628282d {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d628282d(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d628282d

// @f4 0x140553610  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_de5fa4cf {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_de5fa4cf(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_de5fa4cf

// @f4 0x140553620  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_e6a7dd07 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_e6a7dd07(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_e6a7dd07

// @f4 0x140553630  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_eea0087e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_eea0087e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_eea0087e

// @f4 0x140553640  VC/functional:239
namespace ns_std_Func_impl_Get_SetPapyrusVarFunctor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_SetPapyrusVarFunctor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_SetPapyrusVarFunctor

// @f4 0x140553650  VC/sstream:359
uint32_t std_basic_stringbuf_Getstate(uint64_t self,uint8_t _Mode)

{

  uint32_t value1;

  value1 = 0;

  if ((_Mode & 1) == 0) {

    value1 = 4;

  }

  if ((_Mode & 2) == 0) {

    value1 = value1 | 2;

  }

  if ((_Mode & 8) != 0) {

    value1 = value1 | 8;

  }

  if ((_Mode & 4) != 0) {

    value1 = value1 | 0x10;

  }

  return value1;

}

// @f4 0x140553680  VC/sstream:315
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init {
extern void (*imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* streambuf, char* begin, char* current, char* end);
extern void (*imp_setp_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* streambuf, char* begin, char* current, char* end);
extern char* (*imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* streambuf);

char* std_allocator_char_allocate_Debris(void* buffer, size_t count);

struct StreamBuf
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    char* endPtr;
    uint32_t mode;
    uint32_t unk74;
};

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init(StreamBuf* object, const char* _Ptr, size_t _Count, uint32_t _State)
{
    object->endPtr = 0;
    object->mode = _State;
    if (_Count == 0)
        return;
    if ((_State & 6) == 6)
        return;
    char* buffer = std_allocator_char_allocate_Debris(&object->unk74, _Count);
    memcpy(buffer, _Ptr, _Count);
    char* end = buffer + _Count;
    object->endPtr = end;
    if (!(object->mode & 4))
        imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, buffer, end);
    uint32_t flags = object->mode;
    if (!(flags & 2)) {
        imp_setp_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, (flags & 0x10) ? end : buffer, end);
        if (imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(object) == 0)
            imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, 0, buffer);
    }
    object->mode |= 1;
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init

// @f4 0x1405537b0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSScrapArray {
// src: RTTI -- std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_Callable_fun_BSScrapArray[];   // vtable of this _Func_impl (src: executable RTTI)
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* std_Func_impl_Move_Callable_fun_BSScrapArray(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = std_Func_impl_vftable_Callable_fun_BSScrapArray;
        where->callable = self->callable;
    }
    (void)scratch;
    return where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSScrapArray

// @f4 0x140553830  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_13e98d26 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_13e98d26;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_13e98d26), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_13e98d26

// @f4 0x1405538a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2d6b8ee0 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2d6b8ee0;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2d6b8ee0;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_2d6b8ee0

// @f4 0x140553940  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_3265f8f8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3265f8f8;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3265f8f8f18f753faed2cfea48d6fee5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_3265f8f8_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3265f8f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_3265f8f8

// @f4 0x1405539c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_37beb9fc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_37beb9fc;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_37beb9fc), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_37beb9fc

// @f4 0x140553a30  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_48efb91e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_48efb91e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_48efb91e), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_48efb91e

// @f4 0x140553aa0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_4ebcbf81 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4ebcbf81;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4ebcbf81;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_4ebcbf81

// @f4 0x140553b40  VC/functional:239
namespace ns_std_Func_impl_Move_Interface3D {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_Interface3D[];

Object* std_Func_impl_Move_Interface3D(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Interface3D;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Interface3D

// @f4 0x140553ba0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_8011a55e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_8011a55e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_8011a55e), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_8011a55e

// @f4 0x140553c10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_80b87164 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_80b87164;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_80b87164), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_80b87164

// @f4 0x140553c80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_8698aa50 {
// Clone of a std::function implementation object that holds a three-pointer lambda and a thread
// scrap-heap allocator (vtable: src: RTTI). Allocates from the thread's scrap heap when no
// storage is given, then copies the vtable and the captured values.
class HeapManager;
class ScrapHeap;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);

extern const void* std_Func_impl_vftable_lambda_8698aa50[];

struct CapturedValues
{
    void* unk00;
    void* unk08;
    void* unk10;
};

// Stands in for BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ~ScrapAllocator() {}
    void* Allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
};

struct ScrapFunctionImpl
{
    const void* const* vtable;
    CapturedValues callee;
    void* allocator;

    ScrapFunctionImpl* std_Func_impl_Move_lambda_8698aa50(void* where) const;
};

ScrapFunctionImpl* ScrapFunctionImpl::std_Func_impl_Move_lambda_8698aa50(void* _Where) const
{
    _Where = _Where ? _Where : ScrapAllocator().Allocate(sizeof(ScrapFunctionImpl));
    ScrapFunctionImpl* copy = static_cast<ScrapFunctionImpl*>(_Where);
    if (copy)
    {
        copy->vtable = std_Func_impl_vftable_lambda_8698aa50;
        copy->callee = callee;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_8698aa50

// @f4 0x140553d10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_9ef11ac1 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_9ef11ac1;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_9ef11ac1), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_9ef11ac1

// @f4 0x140553d80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a268fc89 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_a268fc89;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa268fc89
{
};

struct Lambdaa268fc89FuncImpl
{
    template <class Other>
    Lambdaa268fc89FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_a268fc89), callee(func), allocator(al)
    {
    }
    Lambdaa268fc89FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa268fc89 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa268fc89FuncImpl* Lambdaa268fc89FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdaa268fc89FuncImpl(callee);
    return static_cast<Lambdaa268fc89FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_a268fc89

// @f4 0x140553df0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_b0b33eca {
struct ScrapHeap;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const unsigned char std_Func_impl_vftable_lambda_b0b33eca[];

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(void* buffer);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// Stateless scrap-heap allocator used by the std::function implementation.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
    uint32_t allocationCount;

    ThreadScrapAllocator() {}
    ThreadScrapAllocator(const ThreadScrapAllocator&) {}

    void* Allocate(size_t bytes, size_t alignment) const
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), bytes, alignment);
    }
};

// Callable held by the ForEachResult(unsigned, float) std::function.  // src: PDB 1.10.155
struct ForEachCallable
{
    const void* vftable;
    ThreadScrapAllocator allocator;
};

// Base of the callable, the type returned by _Move.  // src: PDB 1.10.155
struct FuncBase
{
    const void* vftable;
};

// _Move of the ForEachResult(unsigned, float) lambda functor: relocate into
// caller storage when provided, otherwise clone into a fresh scrap block.  // src: PDB 1.10.155
FuncBase* std_Func_impl_Move_lambda_b0b33eca(ForEachCallable* self, FuncBase* storage)
{
    int initState;
    reinterpret_cast<std::atomic<int>*>(&initState)->store(0, std::memory_order_relaxed);

    if (!storage)
        storage = static_cast<FuncBase*>(self->allocator.Allocate(sizeof(ForEachCallable), __alignof(ForEachCallable)));

    if (storage)
        storage->vftable = std_Func_impl_vftable_lambda_b0b33eca;

    return storage;
}
}   // namespace ns_std_Func_impl_Move_lambda_b0b33eca

// @f4 0x140553e60  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ba9be308 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ba9be308;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ba9be308;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ba9be308

// @f4 0x140553f00  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_bddc1f6b {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_bddc1f6b;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_bddc1f6b(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_bddc1f6b(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_bddc1f6b;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_bddc1f6b

// @f4 0x140553f80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_beab7441 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_beab7441;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_beab7441), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_beab7441

// @f4 0x140553ff0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_d628282d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_d628282d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_d628282d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_d628282d

// @f4 0x140554090  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_de5fa4cf {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_de5fa4cf;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_de5fa4cf;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_de5fa4cf

// @f4 0x140554120  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_e6a7dd07 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_e6a7dd07;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_e6a7dd07;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_e6a7dd07

// @f4 0x1405541c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_eea0087e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_eea0087e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeea0087e
{
};

struct Lambdaeea0087eFuncImpl
{
    template <class Other>
    Lambdaeea0087eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_eea0087e), callee(func), allocator(al)
    {
    }
    Lambdaeea0087eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaeea0087e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaeea0087eFuncImpl* Lambdaeea0087eFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdaeea0087eFuncImpl(callee);
    return static_cast<Lambdaeea0087eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_eea0087e

// @f4 0x140554230  VC/functional:239
namespace ns_std_Func_impl_Move_SetPapyrusVarFunctor {
// src: PC_PDB_2019 0x140554230

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const void* std_Func_impl_vftable_SetPapyrusVarFunctor;

    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
    void* ScrapHeap_Allocate(void* heap, size_t size, size_t alignment);
    void* BSFixedString_ctor_2(void* dst, const void* src);
}


struct SetPapyrusVarFunctor {
    RefCounted* ref;
    BSFixedString string;
    void* value;
};

struct SetPapyrusVarFunctorImpl {
    const void* vtbl;
    SetPapyrusVarFunctor functor;
    void* _Move(void* _Where);
};

struct BSTThreadScrapSTLAllocator {
    volatile unsigned int pad;
    BSTThreadScrapSTLAllocator() : pad(0) {}
};

void* SetPapyrusVarFunctorImpl::_Move(void* _Where)
{
    BSTThreadScrapSTLAllocator alloc;
    SetPapyrusVarFunctorImpl* obj = (SetPapyrusVarFunctorImpl*)_Where;
    if (!obj)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        obj = (SetPapyrusVarFunctorImpl*)ScrapHeap_Allocate(heap, 0x28, 8);
    }

    if (obj)
    {
        obj->vtbl = &std_Func_impl_vftable_SetPapyrusVarFunctor;

        obj->functor.ref = this->functor.ref;
        if (this->functor.ref)
        {
            _InterlockedIncrement(&this->functor.ref->refCount);
        }

        BSFixedString_ctor_2(&obj->functor.string, &this->functor.string);

        obj->functor.value = this->functor.value;
    }

    return obj;
}
}   // namespace ns_std_Func_impl_Move_SetPapyrusVarFunctor

// @f4 0x1405542e0  VC/functional:515
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    bool IsLocal() const
    {
        return static_cast<const void*>(implementation) == inlineStorage;
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(!IsLocal());
            implementation = 0;
        }
    }

    void std_Func_class_Resetm_BSContainer(FunctionStorage&& source);
};

void FunctionStorage::std_Func_class_Resetm_BSContainer(FunctionStorage&& source)
{
    if (!source.implementation)
        implementation = 0;
    else if (source.IsLocal())
    {
        implementation = source.implementation->_Move(inlineStorage);
        source.Clear();
    }
    else
    {
        implementation = source.implementation;
        source.implementation = 0;
    }
}

// @f4 0x1405543b0  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSScrapArray {
extern void* bool_cdecl_BSScrapArray_BSScript_Variable_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f13d0.
void* std_Func_impl_Target_type_Callable_fun_BSScrapArray()
{
    return &bool_cdecl_BSScrapArray_BSScript_Variable_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSScrapArray

// @f4 0x1405543c0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_13e98d26 {
extern void* lambda_13e98d26_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16e0.
void* std_Func_impl_Target_type_lambda_13e98d26()
{
    return &lambda_13e98d26_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_13e98d26

// @f4 0x1405543d0  VC/functional:239
extern void* lambda_2d6b8ee0_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1420.
void* std_Func_impl_Target_type_lambda_2d6b8ee0()
{
    return &lambda_2d6b8ee0_RTTI_Type_Descriptor;
}

// @f4 0x1405543e0  VC/functional:239
extern void* lambda_3265f8f8_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1350.
void* std_Func_impl_Target_type_lambda_3265f8f8()
{
    return &lambda_3265f8f8_RTTI_Type_Descriptor;
}

// @f4 0x1405543f0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_37beb9fc {
extern void* lambda_37beb9fc_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1720.
void* std_Func_impl_Target_type_lambda_37beb9fc()
{
    return &lambda_37beb9fc_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_37beb9fc

// @f4 0x140554400  VC/functional:239
extern void* lambda_48efb91e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1760.
void* std_Func_impl_Target_type_lambda_48efb91e()
{
    return &lambda_48efb91e_RTTI_Type_Descriptor;
}

// @f4 0x140554410  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_4ebcbf81 {
extern void* lambda_4ebcbf81_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1560.
void* std_Func_impl_Target_type_lambda_4ebcbf81()
{
    return &lambda_4ebcbf81_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_4ebcbf81

// @f4 0x140554420  VC/functional:239
namespace ns_std_Func_impl_Target_type_Interface3D {
extern void* lambda_541a261e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1290.
void* std_Func_impl_Target_type_Interface3D()
{
    return &lambda_541a261e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Interface3D

// @f4 0x140554430  VC/functional:239
extern void* lambda_8011a55e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1620.
void* std_Func_impl_Target_type_lambda_8011a55e()
{
    return &lambda_8011a55e_RTTI_Type_Descriptor;
}

// @f4 0x140554440  VC/functional:239
extern void* lambda_80b87164_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16a0.
void* std_Func_impl_Target_type_lambda_80b87164()
{
    return &lambda_80b87164_RTTI_Type_Descriptor;
}

// @f4 0x140554450  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_8698aa50 {
extern void* lambda_8698aa50_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1520.
void* std_Func_impl_Target_type_lambda_8698aa50()
{
    return &lambda_8698aa50_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_8698aa50

// @f4 0x140554460  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_9ef11ac1 {
extern void* lambda_9ef11ac1_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15e0.
void* std_Func_impl_Target_type_lambda_9ef11ac1()
{
    return &lambda_9ef11ac1_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_9ef11ac1

// @f4 0x140554470  VC/functional:239
extern void* lambda_a268fc89_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17a0.
void* std_Func_impl_Target_type_lambda_a268fc89()
{
    return &lambda_a268fc89_RTTI_Type_Descriptor;
}

// @f4 0x140554480  VC/functional:239
extern void* lambda_b0b33eca_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15a0.
void* std_Func_impl_Target_type_lambda_b0b33eca()
{
    return &lambda_b0b33eca_RTTI_Type_Descriptor;
}

// @f4 0x140554490  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_ba9be308 {
extern void* lambda_ba9be308_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1460.
void* std_Func_impl_Target_type_lambda_ba9be308()
{
    return &lambda_ba9be308_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_ba9be308

// @f4 0x1405544a0  VC/functional:239
extern void* lambda_bddc1f6b_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f12d0.
void* std_Func_impl_Target_type_lambda_bddc1f6b()
{
    return &lambda_bddc1f6b_RTTI_Type_Descriptor;
}

// @f4 0x1405544b0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_beab7441 {
extern void* lambda_beab7441_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17e0.
void* std_Func_impl_Target_type_lambda_beab7441()
{
    return &lambda_beab7441_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_beab7441

// @f4 0x1405544c0  VC/functional:239
extern void* lambda_d628282d_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14a0.
void* std_Func_impl_Target_type_lambda_d628282d()
{
    return &lambda_d628282d_RTTI_Type_Descriptor;
}

// @f4 0x1405544d0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_de5fa4cf {
extern void* lambda_de5fa4cf_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1310.
void* std_Func_impl_Target_type_lambda_de5fa4cf()
{
    return &lambda_de5fa4cf_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_de5fa4cf

// @f4 0x1405544e0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_e6a7dd07 {
extern void* lambda_e6a7dd07_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14e0.
void* std_Func_impl_Target_type_lambda_e6a7dd07()
{
    return &lambda_e6a7dd07_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_e6a7dd07

// @f4 0x1405544f0  VC/functional:239
extern void* lambda_eea0087e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1660.
void* std_Func_impl_Target_type_lambda_eea0087e()
{
    return &lambda_eea0087e_RTTI_Type_Descriptor;
}

// @f4 0x140554500  VC/functional:239
extern void* SetPapyrusVarFunctor_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1390.
void* std_Func_impl_Target_type_SetPapyrusVarFunctor()
{
    return &SetPapyrusVarFunctor_RTTI_Type_Descriptor;
}

// @f4 0x140554510  VC/functional:516
namespace ns_std_Func_class_Tidy_BSContainer_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSContainer_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSContainer_uint

// @f4 0x140554540  VC/functional:515
namespace ns_std_Func_class_Tidy_Interface3D {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Interface3D(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Interface3D

// @f4 0x140554570  VC/functional:516
namespace ns_std_Func_class_Tidy_char {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_char(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_char

// @f4 0x1405545a0  VC/functional:514
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_TESScriptFunctions_Console(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console

// @f4 0x1405545d0  VC/functional:515
namespace ns_std_Func_class_Tidy_BSScrapArray {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScrapArray(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScrapArray

// @f4 0x1405546b0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_fun {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_fun(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_fun

// @f4 0x140554700  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_13e98d26 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_13e98d26(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_13e98d26

// @f4 0x140554750  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2d6b8ee0 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_2d6b8ee0(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2d6b8ee0

// @f4 0x1405547a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3265f8f8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_3265f8f8(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3265f8f8

// @f4 0x1405547f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_beab7441 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_beab7441(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_beab7441

// @f4 0x140554840  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_48efb91e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_48efb91e(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_48efb91e

// @f4 0x140554890  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4ebcbf81 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_4ebcbf81(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4ebcbf81

// @f4 0x1405548e0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_8011a55e(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x140554930  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b0b33eca {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_b0b33eca(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b0b33eca

// @f4 0x140554980  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_8698aa50 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_8698aa50(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_8698aa50

// @f4 0x1405549d0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_9ef11ac1 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_9ef11ac1(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_9ef11ac1

// @f4 0x140554a20  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_37beb9fc {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_37beb9fc(ArrayAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_37beb9fc

// @f4 0x140554a70  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_80b87164 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_80b87164(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_80b87164

// @f4 0x140554ac0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ba9be308 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ba9be308(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ba9be308

// @f4 0x140554b10  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a268fc89 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_a268fc89(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a268fc89

// @f4 0x140554b60  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_d628282d(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x140554bb0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_de5fa4cf {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_de5fa4cf(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_de5fa4cf

// @f4 0x140554c00  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_e6a7dd07 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_e6a7dd07(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_e6a7dd07

// @f4 0x140554c50  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eea0087e {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_eea0087e(ArrayAllocator* allocator, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eea0087e

// @f4 0x140554ca0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_SetPapyrusVarFunctor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_SetPapyrusVarFunctor(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_SetPapyrusVarFunctor

// @f4 0x140554cf0  VC/xmemory0:590
namespace ns_std_allocator_allocate_Interface3D {
// std_allocator_allocate_Interface3D: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Interface3D(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Interface3D(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Interface3D

// @f4 0x140554d60  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_bddc1f6b {
// std_allocator_allocate_lambda_bddc1f6b: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_bddc1f6b(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_bddc1f6b(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_bddc1f6b

// @f4 0x140554ef0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_fun {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_fun(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_fun

// @f4 0x140554f40  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_13e98d26 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_13e98d26(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_13e98d26

// @f4 0x140554f90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_37beb9fc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_37beb9fc(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_37beb9fc

// @f4 0x140554fe0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_2d6b8ee0(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x140555030  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_de5fa4cf {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_de5fa4cf(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_de5fa4cf

// @f4 0x140555080  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_48efb91e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_48efb91e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_48efb91e

// @f4 0x1405550d0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_80b87164 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_80b87164(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_80b87164

// @f4 0x140555120  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_8011a55e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_8011a55e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_8011a55e

// @f4 0x140555170  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b0b33eca {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_b0b33eca(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b0b33eca

// @f4 0x1405551c0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a268fc89 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_a268fc89(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a268fc89

// @f4 0x140555210  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4ebcbf81 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_4ebcbf81(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4ebcbf81

// @f4 0x140555260  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ba9be308(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x1405552b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_8698aa50 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_8698aa50(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_8698aa50

// @f4 0x140555300  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_9ef11ac1 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_9ef11ac1(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_9ef11ac1

// @f4 0x140555350  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_e6a7dd07 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_e6a7dd07(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_e6a7dd07

// @f4 0x1405553a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d628282d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_d628282d(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d628282d

// @f4 0x1405553f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_beab7441 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_beab7441(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_beab7441

// @f4 0x140555440  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3265f8f8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_3265f8f8(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3265f8f8

// @f4 0x140555490  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eea0087e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_eea0087e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eea0087e

// @f4 0x1405554e0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_SetPapyrusVarFunctor(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x140555530  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Interface3D {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Interface3D(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Interface3D

// @f4 0x140555570  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_bddc1f6b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_bddc1f6b(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_bddc1f6b

// @f4 0x1405558c0  VC/sstream:121
namespace ns_std_basic_stringbuf_overflow {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    public:
        T* allocate(size_t _Count);
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kAllocated = 1,  // the buffer was allocated here
        kConstant = 2,   // the buffer may not be written
        kNoread = 4,     // the buffer may not be read
        kAppend = 8      // writes go to the end
    };

    virtual int overflow(int _Meta);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// std::allocator<char>::deallocate (shared code, bound in the shared symbol map)
void std_allocator_char_deallocate_GlobalFunc(std::allocator<char>* apAllocator, char* _Ptr, size_t _Count);

// src: PC_PDB_2019 0x1405558c0 (std::basic_stringbuf<char>::overflow)
int ConsoleStringBuf::overflow(int _Meta)
{
    const int eof = -1;
    if (_Mystate & kConstant) {
        return eof;
    } else if (_Meta == eof) {
        return 0;
    }

    if ((_Mystate & kAppend) && pptr() != nullptr && pptr() < _Seekhigh) {
        setp(pbase(), _Seekhigh, epptr());
    }

    if (pptr() != nullptr && pptr() < epptr()) {
        *_Pninc() = static_cast<char>(_Meta);
        return _Meta;
    }

    // Grow the buffer by half (at least 32 characters, staying under INT_MAX) and store the character.
    const size_t _Oldsize = pptr() == nullptr ? 0 : epptr() - eback();
    size_t _Newsize = _Oldsize;
    size_t _Inc = _Newsize / 2 < 32 ? 32 : _Newsize / 2;
    while (0 < _Inc && 0x7fffffff - _Inc < _Newsize) {
        _Inc /= 2;
    }
    if (_Inc == 0) {
        return eof;
    }

    _Newsize += _Inc;
    char* _Newptr = _Al.allocate(_Newsize);
    char* _Oldptr = eback();
    if (0 < _Oldsize) {
        memcpy(_Newptr, _Oldptr, _Oldsize);
    }

    if (_Oldsize == 0) {
        _Seekhigh = _Newptr;
        setp(_Newptr, _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr, _Newptr + 1);
        }
    } else {
        _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
        setp(_Newptr + (pbase() - _Oldptr), _Newptr + (pptr() - _Oldptr), _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr + (gptr() - _Oldptr), pptr() + 1);
        }
    }

    if (_Mystate & kAllocated) {
        std_allocator_char_deallocate_GlobalFunc(&_Al, _Oldptr, _Oldsize);
    }
    _Mystate |= kAllocated;

    *_Pninc() = static_cast<char>(_Meta);
    return _Meta;
}
}   // namespace ns_std_basic_stringbuf_overflow

// @f4 0x140555b60  VC/sstream:191
namespace ns_std_basic_stringbuf_pbackfail {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) void gbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2   // the buffer may not be written
    };

    virtual int pbackfail(int _Meta);

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140555b60 (std::basic_stringbuf<char>::pbackfail)
int ConsoleStringBuf::pbackfail(int _Meta)
{
    const int eof = -1;
    if (gptr() == nullptr || gptr() <= eback()) {
        return eof;
    }
    if (_Meta != eof && static_cast<char>(_Meta) != gptr()[-1] && (_Mystate & kConstant)) {
        return eof;
    }
    gbump(-1);
    if (_Meta != eof) {
        *gptr() = static_cast<char>(_Meta);
    } else {
        _Meta = 0;
    }
    return _Meta;
}
}   // namespace ns_std_basic_stringbuf_pbackfail

// @f4 0x140555c30  VC/sstream:228
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekoff {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekoff(long long _Off, int _Way, int _Which);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555c30 (std::basic_stringbuf<char>::seekoff)
std::fpos<int> ConsoleStringBuf::seekoff(long long _Off, int _Way, int _Which)
{
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if ((_Which & kIn) && gptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur && (_Which & kOut) == 0) {
            _Off += gptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Which & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Which & kOut) && pptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur) {
            _Off += pptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else if (_Off != 0) {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekoff

// @f4 0x140555e60  VC/sstream:281
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekpos {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}
        operator long long() const { return _Myoff + _Fpos; }

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekpos(std::fpos<int> _Ptr, int _Mode);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555e60 (std::basic_stringbuf<char>::seekpos)
std::fpos<int> ConsoleStringBuf::seekpos(std::fpos<int> _Ptr, int _Mode)
{
    long long _Off = static_cast<long long>(_Ptr);
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if (_Off == std::_BADOFF) {
    } else if ((_Mode & kIn) && gptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Mode & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Mode & kOut) && pptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekpos

// @f4 0x140556000  VC/sstream:208
namespace ns_std_basic_stringbuf_underflow {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* egptr() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2,  // the buffer may not be written
        kNoread = 4     // the buffer may not be read
    };

    virtual int underflow();

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140556000 (std::basic_stringbuf<char>::underflow)
int ConsoleStringBuf::underflow()
{
    const int eof = -1;
    if (gptr() == nullptr) {
        return eof;
    } else if (gptr() < egptr()) {
        return static_cast<unsigned char>(*gptr());
    } else if ((_Mystate & kNoread) || pptr() == nullptr || (pptr() <= gptr() && _Seekhigh <= gptr())) {
        return eof;
    } else {
        if (_Seekhigh < pptr()) {
            _Seekhigh = pptr();
        }
        setg(eback(), gptr(), _Seekhigh);
        return static_cast<unsigned char>(*gptr());
    }
}
}   // namespace ns_std_basic_stringbuf_underflow

// @f4 0x1429d1da0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console

// @f4 0x1429d1dd0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptFunctions_Console()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d1de0  bscore/BSTScatterTable.h:163
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESScriptFunctions_Console {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESScriptFunctions_Console

// @f4 0x1429d1e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console

// @f4 0x1429d1e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console

// @f4 0x1429d1e50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console);
}

// @f4 0x1429d1e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console

// @f4 0x1429d1e70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console

// @f4 0x1429d1e80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console

// @f4 0x1429d1e90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console

// @f4 0x1429d1ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console

// @f4 0x1429d1eb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console

// @f4 0x1429d1ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console

// @f4 0x1429d1ed0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console);
}

// @f4 0x1429d1ee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console

// @f4 0x1429d1ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console

// @f4 0x1429d1f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console

// @f4 0x1429d1f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console

// @f4 0x1429d1f20  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console

// @f4 0x1429d1f40  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console

// @f4 0x1429d1f60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1f80  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console);
}

// @f4 0x1429d1fa0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1fc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureSandboxExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console

// @f4 0x1429d1fe0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console

// @f4 0x1429d2000  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d2020  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console

// @f4 0x1429d2040  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d2060  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console

// @f4 0x1429d2080  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console);
}

// @f4 0x1429d20a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console

// @f4 0x1429d20c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d20e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console

// @f4 0x1429d2110  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float real_41700000;
extern float DEG_15_TESScriptFunctions_Console;

void init_DEG_15_TESScriptFunctions_Console()
{
	DEG_15_TESScriptFunctions_Console = real_41700000 * DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_DEG_15_TESScriptFunctions_Console

// @f4 0x1429d2130  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESScriptFunctions_Console {
extern float DEG_TO_RAD_TESScriptFunctions_Console;
extern float DEG_1_TESScriptFunctions_Console;

void init_DEG_1_TESScriptFunctions_Console()
{
    DEG_1_TESScriptFunctions_Console = DEG_TO_RAD_TESScriptFunctions_Console;
}
}   // namespace ns_init_DEG_1_TESScriptFunctions_Console

// @f4 0x1429d2150  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console {
extern unsigned char EmptyIdentifierSC_TESScriptFunctions_Console[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptFunctions_Console, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console

// @f4 0x1429d2160  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console {
extern float fHk2BSScaleSC_TESScriptFunctions_Console;
extern float fBS2HkScaleSC_TESScriptFunctions_Console;

float init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console()
{
    fBS2HkScaleSC_TESScriptFunctions_Console = 1.0f / fHk2BSScaleSC_TESScriptFunctions_Console;
    return 1.0f / fHk2BSScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console

// @f4 0x1429d2180  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESScriptFunctions_Console;
extern float fMaxAngleToConsiderForwardC_TESScriptFunctions_Console;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions_Console()
{
    fMaxAngleToConsiderForwardC_TESScriptFunctions_Console = DEG_15_TESScriptFunctions_Console;
}

// @f4 0x1429d21a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console {
extern float DEG_15_TESScriptFunctions_Console;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console = DEG_15_TESScriptFunctions_Console;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console

// @f4 0x1429d21c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float fSmallAngleS_TESScriptFunctions_Console;

void init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console()
{
    fSmallAngleS_TESScriptFunctions_Console = DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console

// @f4 0x1429d21e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float fSmallAngleSpeedS_TESScriptFunctions_Console;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console()
{
    fSmallAngleSpeedS_TESScriptFunctions_Console = DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console

// @f4 0x1429d2200  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESScriptFunctions_Console, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console

// @f4 0x1429d2230  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESScriptFunctions_Console[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console();

void init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESScriptFunctions_Console, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console

// @f4 0x1429d2260  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESScriptFunctions_Console, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console

// @f4 0x1429d2290  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESScriptFunctions_Console, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console

// @f4 0x1429d22c0  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESScriptFunctions_Console[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESScriptFunctions_Console, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console);
}

// @f4 0x1429d22f0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sUserFlagConditional_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESScriptFunctions_Console, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console

// @f4 0x1429d2320  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console {
extern float fBS2HkScaleSC_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_m128_f32_1_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_m128_f32_2_TESScriptFunctions_Console;

void init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console()
{
	vBS2HkScaleSC_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
	vBS2HkScaleSC_m128_f32_1_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
	vBS2HkScaleSC_m128_f32_2_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console

// @f4 0x1429d2350  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console {
extern float fHk2BSScaleSC_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_m128_f32_1_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_m128_f32_2_TESScriptFunctions_Console;

void init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console()
{
	vHk2BSScaleSC_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
	vHk2BSScaleSC_m128_f32_1_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
	vHk2BSScaleSC_m128_f32_2_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console

// @f4 0x142b6c8a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console

// @f4 0x142b6c900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions_Console

// @f4 0x142b6c910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TESScriptFunctions_Console

// @f4 0x142b6c920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TESScriptFunctions_Console

// @f4 0x142b6c930
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TESScriptFunctions_Console()
{
}

// @f4 0x142b6c940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions_Console

// @f4 0x142b6c950
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions_Console

// @f4 0x142b6c960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions_Console

// @f4 0x142b6c970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESScriptFunctions_Console

// @f4 0x142b6c980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions_Console

// @f4 0x142b6c990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESScriptFunctions_Console

// @f4 0x142b6c9a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESScriptFunctions_Console

// @f4 0x142b6c9b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESScriptFunctions_Console()
{
}

// @f4 0x142b6c9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESScriptFunctions_Console

// @f4 0x142b6c9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions_Console

// @f4 0x142b6c9e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions_Console

// @f4 0x142b6c9f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_TESScriptFunctions_Console

// @f4 0x142b6ca00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_TESScriptFunctions_Console

// @f4 0x142b6ca10
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca20
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142b6ca40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_TESScriptFunctions_Console

// @f4 0x142b6ca50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_TESScriptFunctions_Console

// @f4 0x142b6ca60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_TESScriptFunctions_Console

// @f4 0x142b6ca80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_TESScriptFunctions_Console

// @f4 0x142b6caa0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_TESScriptFunctions_Console

// @f4 0x142b6cab0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }

// @f4 0x142b6cac0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6cad0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_TESScriptFunctions_Console

// @f4 0x142b6caf0
namespace ns_atexit_Script_ShowLightBounds_objname {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char objname;
void BSFixedString_dtor(void *object);

void atexit_Script_ShowLightBounds_objname() { BSFixedString_dtor(&objname); }
}   // namespace ns_atexit_Script_ShowLightBounds_objname

// @f4 0x142b6cb00
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sBaseObjectNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console

// @f4 0x142b6cb10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sEmptyStateNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console

// @f4 0x142b6cb20
namespace ns_atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC() { BSFixedString_dtor(&anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC); }
}   // namespace ns_atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC

// @f4 0x142b6cb30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sSelfVarNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console

// @f4 0x142b6cb40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sStateVarNameC_TESScriptFunctions_Console); }

// @f4 0x142b6cb50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console

// @f4 0x142b6cb60
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console() { BSFixedString_dtor(&sUserFlagConditional_TESScriptFunctions_Console); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console
