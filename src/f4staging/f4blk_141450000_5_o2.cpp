// src/f4staging/f4blk_141450000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141455050
namespace f4m_141455050 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;
    struct StaticFunctionTag;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
        ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3>
    class NativeFunction3 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3);

        NativeFunction3(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141455050
    template <>
    NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, ArrayWrapper<Variable>>::NativeFunction3(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, true, 3)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(5);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(2);
        paramType = &params[1].type;
        *paramType = MakeType(2);
        paramType = &params[2].type;
        *paramType = MakeArrayType(MakeType(6));
    }
}
}   // namespace f4m_141455050

// @f4 0x141455130
namespace f4m_141455130 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db3bb8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_141455130(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 5);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db3bb8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(2);
		kArray[3].kType = TypeInfo(2);
		kArray[4].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141455130

// @f4 0x141455230
namespace f4m_141455230 {
class BSFixedString;

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is FUN_141454cb0.
    class NativeLatentFunctionBase_FUN_141454cb0
    {
    public:
        NativeLatentFunctionBase_FUN_141454cb0(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_FUN_141454cb0();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1>
    class NativeLatentFunction1 : public NativeLatentFunctionBase_FUN_141454cb0
    {
    public:
        NativeLatentFunction1(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction1();
    };
}

template <>
BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, const BSFixedString&, uint32_t>::NativeLatentFunction1(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_FUN_141454cb0(name, className, parameterCount, extra)
{
    extra = TypeInfo(2);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace f4m_141455230

// @f4 0x141455280
namespace f4m_141455280 {
extern const unsigned char DAT_142db38d8[];

// src: PDB 1.10.155
struct BSScriptTypeInfo {
    union {
        int rawType;
        void* complexTypeInfo;
    } data;
};

// src: PDB 1.10.155
struct NativeLatentFunction {
    void* vftable;
    unsigned int refCount;
    unsigned int reserved;
    const char* name;
    const char* objName;
    const char* stateName;
    BSScriptTypeInfo retType;
    unsigned char descTable[0x10];
    bool isStatic;
    bool callableFromTasklet;
    bool latent;

    // BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag,void,float>::NativeLatentFunction1 // src: PDB 1.10.155
    NativeLatentFunction* FUN_141455280(const char* name, const char* objName, void* stub, BSScriptTypeInfo retType);
};

extern "C" void FUN_1413c81c0(NativeLatentFunction* self, const char* name, const char* objName, void* stub, BSScriptTypeInfo retType);

NativeLatentFunction* NativeLatentFunction::FUN_141455280(const char* name, const char* objName, void* stub, BSScriptTypeInfo retType)
{
    FUN_1413c81c0(this, name, objName, stub, retType);
    this->vftable = (void*)DAT_142db38d8;
    retType.data.complexTypeInfo = nullptr;
    retType.data.rawType = 0;
    this->retType = retType;
    bool* latent = &this->latent;
    *latent = true;
    return this;
}
}   // namespace f4m_141455280

// @f4 0x1414552d0
namespace f4m_1414552d0 {
extern const void* const DAT_142db3358; // ??_7?$NativeLatentFunction3@UStaticFunctionTag@BSScript@@VVariable@2@AEBVBSFixedString@@AEBV4@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<BSScript::StaticFunctionTag, Variable, ...> (vtable ??_7?$NativeLatentFunction3@UStaticFunctionTag@BSScript@@VVariable@2@AEBVBSFixedString@@AEBV4@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction3_1414552d0
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction3_1414552d0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141455050(BSScript::StaticFunctionTagLatentNativeFunction3_1414552d0* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction3_1414552d0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<BSScript::StaticFunctionTag, Variable, ...> vtable); Variable is script type 6
StaticFunctionTagLatentNativeFunction3_1414552d0::StaticFunctionTagLatentNativeFunction3_1414552d0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141455050(this, name, className, callback, extra);
    vtable = &DAT_142db3358;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1414552d0

// @f4 0x1414553c0
namespace f4m_1414553c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1414553c0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1414553c0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1414553c0

// @f4 0x1414554c0
namespace f4m_1414554c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2c634954 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2c634954* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_2c634954* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2c634954* CachedErrorMessageImpl_2c634954::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414554c0

// @f4 0x141455530
namespace f4m_141455530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455530(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455530

// @f4 0x141455590
namespace f4m_141455590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455590(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455590

// @f4 0x1414555f0
namespace f4m_1414555f0 {
struct MemoryManager;
struct StaticNativeFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(StaticNativeFunction* function);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct StaticNativeFunction
{
    StaticNativeFunction* FUN_1414555f0(uint32_t deleteFlags);
};

StaticNativeFunction* StaticNativeFunction::FUN_1414555f0(uint32_t deleteFlags)
{
    FUN_14270dc70(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414555f0

// @f4 0x141455650
namespace f4m_141455650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455650(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455650

// @f4 0x1414556b0
namespace f4m_1414556b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414556b0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414556b0

// @f4 0x141455710
namespace f4m_141455710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455710(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455710

// @f4 0x141455770
namespace f4m_141455770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455770(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455770

// @f4 0x1414557d0
namespace f4m_1414557d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414557d0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414557d0

// @f4 0x141455830
namespace f4m_141455830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455830(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455830

// @f4 0x141455890
namespace f4m_141455890 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141455890(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141455890

// @f4 0x1414558f0
namespace f4m_1414558f0 {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(ManagedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* FUN_1414558f0(ManagedObject* object, uint32_t flags)
{
    FUN_14270dc70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1414558f0

// @f4 0x141455950
namespace f4m_141455950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141455950(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141455950

// @f4 0x1414559b0
namespace f4m_1414559b0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1414559b0 {
    const void* const* vftable;

    EventSink1414559b0* FUN_1414559b0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1414559b0* EventSink1414559b0::FUN_1414559b0(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414559b0

// @f4 0x141455a00
namespace f4m_141455a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141455a00(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141455a00

// @f4 0x141455a50
namespace f4m_141455a50 {
extern "C" {
    uint32_t FUN_1404de1a0(const void* var);
    void FUN_1426f0960(void* var);
}

struct TypeInfo_141455a50 {
    uint64_t raw;
    TypeInfo_141455a50(uint32_t t = 0) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = t; }
};

struct Variable_141455a50 {
    TypeInfo_141455a50 type;
    uint64_t value;

    Variable_141455a50(TypeInfo_141455a50 t) : type(t), value(0) {}
    ~Variable_141455a50() { FUN_1426f0960(this); }

    void Swap(Variable_141455a50& other) {
        TypeInfo_141455a50 t = type;
        uint64_t v = value;
        type = other.type;
        other.type = t;
        value = other.value;
        other.value = v;
    }
};

// Invokes a native static script function and packs its return value into outResult.
// src: PC_PDB_2019 0x141455a50
bool CallStub_141455a50(
    Variable_141455a50& self,
    int32_t (*fn)(void*, uint32_t, void*, int32_t, int32_t),
    int32_t a1,
    int32_t a2,
    void* vm,
    uint32_t stackId,
    Variable_141455a50& outResult)
{
    (void)self;
    int32_t ret = fn(vm, stackId, nullptr, a1, a2);
    Variable_141455a50 temp(TypeInfo_141455a50(3));
    if (FUN_1404de1a0(&temp) == 3) {
        temp.value = static_cast<uint32_t>(ret);
    }
    temp.Swap(outResult);
    return true;
}
}   // namespace f4m_141455a50

// @f4 0x141455ae0
namespace f4m_141455ae0 {
void FUN_141b41e60(BSFixedString* s) throw();

struct TypeInfo_141455ae0
{
    explicit TypeInfo_141455ae0(uint32_t t) throw() : raw(0) { type = t; }
    TypeInfo_141455ae0(const TypeInfo_141455ae0& o) throw() : raw(o.raw) {}
    union { uint64_t raw; uint32_t type; };
};

struct Variant_141455ae0
{
    Variant_141455ae0(TypeInfo_141455ae0 t) throw() : info(t), value(0) {}
    TypeInfo_141455ae0 info;
    union { int64_t value; int32_t i; };
};

void FUN_1426ef070(Variant_141455ae0* v, BSFixedString* s) throw();
void FUN_1426f0960(Variant_141455ae0* v) throw();

typedef BSFixedString* (*Callback_141455ae0)(BSFixedString* result, void* b, uint32_t c, uint32_t zero, uint32_t a);

struct Out_141455ae0 { uint64_t type; int64_t value; };

bool FUN_141455ae0(void* unused, Callback_141455ae0 fn, uint32_t a, void* b, uint32_t c, Out_141455ae0* out)
{
    BSFixedString s;
    BSFixedString* r = fn(&s, b, c, 0, a);
    Variant_141455ae0 v(TypeInfo_141455ae0(2));
    FUN_1426ef070(&v, r);
    Out_141455ae0* o = out;
    uint64_t t = o->type;
    o->type = v.info.raw;
    int64_t ov = o->value;
    v.info.raw = t;
    int64_t nv = v.value;
    v.value = ov;
    o->value = nv;
    FUN_1426f0960(&v);
    FUN_141b41e60(&s);
    return true;
}
}   // namespace f4m_141455ae0

// @f4 0x141455b80
namespace f4m_141455b80 {
void FUN_141b41e60(BSFixedString* s) throw();

struct TypeInfo_141455b80
{
    explicit TypeInfo_141455b80(uint32_t t) throw() : raw(0) { type = t; }
    TypeInfo_141455b80(const TypeInfo_141455b80& o) throw() : raw(o.raw) {}
    union { uint64_t raw; uint32_t type; };
};

struct Variant_141455b80
{
    Variant_141455b80(TypeInfo_141455b80 t) throw() : info(t), value(0) {}
    TypeInfo_141455b80 info;
    union { int64_t value; int32_t i; };
};

void FUN_1426ef070(Variant_141455b80* v, BSFixedString* s) throw();
void FUN_1426f0960(Variant_141455b80* v) throw();

typedef BSFixedString* (*Callback_141455b80)(BSFixedString* result, void* b, uint32_t c, uint32_t zero, float a);

struct Out_141455b80 { uint64_t type; int64_t value; };

bool FUN_141455b80(void* unused, Callback_141455b80 fn, float a, void* b, uint32_t c, Out_141455b80* out)
{
    BSFixedString s;
    BSFixedString* r = fn(&s, b, c, 0, a);
    Variant_141455b80 v(TypeInfo_141455b80(2));
    FUN_1426ef070(&v, r);
    Out_141455b80* o = out;
    uint64_t t = o->type;
    o->type = v.info.raw;
    int64_t ov = o->value;
    v.info.raw = t;
    int64_t nv = v.value;
    v.value = ov;
    o->value = nv;
    FUN_1426f0960(&v);
    FUN_141b41e60(&s);
    return true;
}
}   // namespace f4m_141455b80

// @f4 0x141455c20
namespace f4m_141455c20 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141455c20: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool FUN_141455c20(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_141455c20

// @f4 0x141455cd0
namespace f4m_141455cd0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction141455cd0)(void* vm, uint32_t stackID, void* base, void* first, void* second, void* third, void* fourth, void* fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction_141455cd0(void* stack, NativeFunction141455cd0 function, void* first, void* second, void* third, void* fourth, void* fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third, fourth, fifth);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return true;
}
}   // namespace f4m_141455cd0

// @f4 0x141455db0
namespace f4m_141455db0 {
struct PapyrusVariable;
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        FUN_1426f0fb0(this, &other);
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());

typedef void (*NativeFunction141455db0)(void* vm, uint32_t stackID, void* base, void* first, void* second, PapyrusVariable third);

// src: reasoned name (calls the static native function pointer with no base object and three arguments, the last a variable, then resets the result to none)
bool CallNativeFunction_141455db0(void* stack, NativeFunction141455db0 function, void* first, void* second, PapyrusVariable third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    {
        PapyrusVariable none;
        FUN_1426f0fb0(&none, &DAT_145a69250);
        uint64_t swapped = result->rawType;
        result->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = result->value;
        result->value = swapped;
        FUN_1426f0960(&none);
    }
    FUN_1426f0960(&third);
    return true;
}
}   // namespace f4m_141455db0

// @f4 0x141455ec0
namespace f4m_141455ec0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction141455ec0)(void* vm, uint32_t stackID, void* base, void* first, bool second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_141455ec0(void* stack, NativeFunction141455ec0 function, void* first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return true;
}
}   // namespace f4m_141455ec0

// @f4 0x141455f70
namespace f4m_141455f70 {
namespace BSScript {

union TypeInfo {
public:
    enum RawType : unsigned int { RawType_None = 0, RawType_Bool = 5 };
    uint64_t value;
    struct {
        RawType rawType;
        unsigned int unused;
    } fields;
    RawType GetRawType() const;
};

class IVirtualMachine {};

class Variable {
    void Assign(const Variable& other);
    void Cleanup();
public:
    TypeInfo VarType;
    uint64_t uiValue;
    void CopyFrom(const Variable& other) { Assign(other); }
    void Dispose() { Cleanup(); }
};

} // namespace BSScript

typedef bool (*StubFn)(BSScript::IVirtualMachine*, unsigned int, void*,
                       const BSFixedString&, const BSFixedString&,
                       BSScript::Variable*);

bool FUN_141455f70(BSScript::Variable& arSelf, StubFn apStub,
                   const BSFixedString& p1, const BSFixedString& p2,
                   BSScript::Variable* p3, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID, BSScript::Variable& arRetValue)
{
    BSScript::Variable temp;
    temp.VarType.value = 0;
    temp.VarType.fields.rawType = BSScript::TypeInfo::RawType_None;
    temp.uiValue = 0;
    temp.CopyFrom(*p3);

    bool result = apStub(apVM, auiStackID, 0, p1, p2, &temp);

    union TypeBits {
        uint64_t bits;
        BSScript::TypeInfo type;
    };
    TypeBits t;
    t.bits = 0;
    t.type.fields.rawType = BSScript::TypeInfo::RawType_Bool;
    BSScript::Variable out;
    out.VarType = t.type;
    out.uiValue = 0;

    uint64_t newValue;
    if (out.VarType.GetRawType() == BSScript::TypeInfo::RawType_Bool)
        newValue = result ? 1 : 0;
    else
        newValue = out.uiValue;

    uint64_t newType = out.VarType.value;
    uint64_t oldType = arRetValue.VarType.value;
    arRetValue.VarType.value = newType;
    out.uiValue = arRetValue.uiValue;
    out.VarType.value = oldType;
    arRetValue.uiValue = newValue;
    out.Dispose();
    p3->Dispose();
    return true;
}
}   // namespace f4m_141455f70
