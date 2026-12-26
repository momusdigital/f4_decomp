// src/f4staging/f4blk_1413f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1413fb0b0
namespace f4m_1413fb0b0 {
// src: PC_PDB_2019 0x1413fb0b0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* DAT_14671e578;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::StubHandler<unsigned int, BGSComponent *, false, NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, TESObjectMISC*, BGSComponent *), BGSComponent *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413fb0b0

// @f4 0x1413fbad0
namespace f4m_1413fbad0 {
// BSFixedString: a pooled engine string, one pointer wide. The destructor is bound by name; the constructor that
// leaves it empty is out of line and called by its address.
class BSFixedString
{
public:
	BSFixedString() {}
	~BSFixedString();
	void FUN_141b41ca0();

	const char* m_data;
};

// The base of BSScript's error messages: its constructor and destructor are out of line, called by address.
struct ScriptErrorMessage;
void FUN_14270a120(ScriptErrorMessage* a_message);
void FUN_14270a140(ScriptErrorMessage* a_message);

struct ScriptErrorMessage
{
	const void* const* m_vtable;  // 00

	ScriptErrorMessage() { FUN_14270a120(this); }
	~ScriptErrorMessage() { FUN_14270a140(this); }
};

// src: RTTI (??_7?$CachedErrorMessageImpl@PEAD@Internal@BSScript@@6B@ at DAT_142d8dfc8).
extern const void* const DAT_142d8dfc8;

// BSScript::Internal::CachedErrorMessageImpl<char*> as it lies in memory: the text and the string it is converted to.
struct CachedErrorMessageText : ScriptErrorMessage
{
	char* m_message;            // 08
	BSFixedString m_converted;  // 10

	CachedErrorMessageText(char* a_message)
	{
		m_vtable = &DAT_142d8dfc8;
		m_message = a_message;
		m_converted.FUN_141b41ca0();
	}
};

// The script virtual machine: slot 0x3C reports an error on a stack with a severity.
struct ScriptMachine
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const ScriptErrorMessage& a_message, unsigned int a_stack, int a_severity);
};

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// The actor value the error is about: slot 0x3A gives its editor name.
struct ActorValueForm
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39();
	virtual const char* GetEditorName();

	void FUN_1413fbad0(const char* a_problem, ScriptMachine* a_machine, unsigned int a_stack);
};

// Reports a script error about this actor value: 'Actor Value "<name>" <problem>.', both parts cut to 79
// characters, as a severity-2 error on the given stack.
void ActorValueForm::FUN_1413fbad0(const char* a_problem, ScriptMachine* a_machine, unsigned int a_stack)
{
	char name[80];
	strncpy_s(name, GetEditorName(), 79);
	name[79] = 0;
	char problem[80];
	strncpy_s(problem, a_problem, 79);
	problem[79] = 0;
	char text[256];
	FormatTextBuffer(text, 256, "Actor Value \"%s\" %s.", name, problem);
	CachedErrorMessageText message(text);
	a_machine->TraceError(message, a_stack, 2);
}
}   // namespace f4m_1413fbad0

// @f4 0x1413fbbe0
namespace f4m_1413fbbe0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESGlobal;
class TESBoundObject;
struct DoorOwner;

namespace BSScript {
    class IVirtualMachine;

    namespace ErrorLogger {
        // How bad a logged script error is.  src: PC_PDB_2019 BSScript::ErrorLogger::Severity
        enum Severity {
            Info = 0,
            Warning = 1,
            Error = 2,
            Fatal = 3
        };
    }
}

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1413fbbe0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1413fbbe0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    explicit BSScrapArray(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1413fbbe0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = Data();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* Data() const { return static_cast<T*>(pBuffer); }

    T* begin() const
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    T* end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (T* it = begin(), *last = end(); it != last; ++it) {
            result = functor(*it);
            if (result != BSContainer::Continue) {
                break;
            }
        }
        return result;
    }

    void Add(const T& item)
    {
        Unknown1413fbbe0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// The form types.  src: PC_PDB_2019 ENUM_FORM_ID
enum ENUM_FORM_ID {
    LVLI_ID = 56,
    ACHR_ID = 65,
    FLST_ID = 94
};

// The base of every form.  src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual bool Unk170() const;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Who owns an item and its condition.  src: PC_PDB_2019 ContainerItemExtra
class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    void* pUnion;
    float fHealthMult;
};

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 (element type)
struct Unknown1413fbbe0KeywordChance {
    void* first;
    uint32_t second;
};

// The level and keyword chances an instance is made for.  src: PC_PDB_2019 INSTANCE_FILTER
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<Unknown1413fbbe0KeywordChance> KeywordChanceA;
};

// An object a leveled list or a script hands out.  src: PC_PDB_2019 CALCED_OBJECT
struct CALCED_OBJECT {
    CALCED_OBJECT() : pObject(nullptr), pOverrideName(nullptr), iCount(0) {}
    CALCED_OBJECT(const CALCED_OBJECT& arOther) { *this = arOther; }

    const CALCED_OBJECT& operator=(const CALCED_OBJECT& arOther);

    TESForm* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

// The leveled list types.  src: PC_PDB_2019 LeveledListAllBelowForce
enum LeveledListAllBelowForce {
    LLABF_NONE = 0
};

// A leveled list.  src: PC_PDB_2019 TESLeveledList
class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arOutA, LeveledListAllBelowForce aeForce, bool abCalcAllLevels, INSTANCE_FILTER* apFilter, const char* apOverrideName);
};

// A leveled item.  src: PC_PDB_2019 TESLevItem (layout)
class TESLevItem : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    TESLeveledList leveledList;
};

class BGSListForm;

// Adds every form of a list.  src: PC_PDB_2019 (lambda of AddNonRefItem)
struct Unknown1413fbbe0AddListItem {
    Unknown1413fbbe0AddListItem(BSScrapArray<CALCED_OBJECT>& arCalcobjA, uint32_t& aruiCount) : rCalcobjA(arCalcobjA), ruiCount(aruiCount) {}

    BSScrapArray<CALCED_OBJECT>& rCalcobjA;
    uint32_t& ruiCount;
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // BGSListForm::ForEachInList.  src: PC_PDB_2019 0x14141daf0
    void FUN_14141daf0(const Unknown1413fbbe0AddListItem& arFunctor);
};

// A handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
};

// A reference in the world.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    int16_t GetCalcLevel() const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT>& arCalcedObjectsA, bool abSilent, TESForm* apContainer);
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// An actor.  src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

namespace ActorUtils {
    bool ShouldRedressForObject(const Actor& arActor, const TESBoundObject& arObject);
}

namespace SendUIMessage {
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& arRef, const TESBoundObject* apObject);
}

void SetDoorMode(DoorOwner* apOwner, bool abMode);

namespace GameScript {
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
}

// The player.  src: f4decomp_symbols.json
extern TESObjectREFR* DAT_1459d6fd0;

// Asks whether the actor has to dress again for an object.  src: PC_PDB_2019 (lambda of AddNonRefItem)
struct Unknown1413fbbe0CheckRedress {
    explicit Unknown1413fbbe0CheckRedress(Actor*& arpActor) : rpActor(arpActor) {}

    BSContainer::ForEachResult operator()(const CALCED_OBJECT& arObject) const
    {
        return ActorUtils::ShouldRedressForObject(*rpActor, *reinterpret_cast<const TESBoundObject*>(arObject.pObject)) ? BSContainer::Stop : BSContainer::Continue;
    }

    Actor*& rpActor;
};

// Adds an item that is not a reference to the target's inventory.  src: PC_PDB_2019 0x1413fbbe0
void FUN_1413fbbe0(TESObjectREFR* apTarget, TESForm* apItem, uint32_t auiCount, bool abSilent, uint32_t auiStackID, BSScript::IVirtualMachine* apVM)
{
    int16_t level = apTarget->GetCalcLevel();
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    switch (apItem->GetFormType()) {
    case LVLI_ID:
        static_cast<TESLevItem*>(apItem)->leveledList.CalculateCurrentFormList(level, static_cast<uint16_t>(auiCount), calcobjA, LLABF_NONE, true, nullptr, nullptr);
        break;
    case FLST_ID:
        if (auiCount > 0) {
            Unknown1413fbbe0AddListItem addItem(calcobjA, auiCount);
            static_cast<BGSListForm*>(apItem)->FUN_14141daf0(addItem);
        } else {
            return;
        }
        break;
    default:
        if (!apItem->Unk170()) {
            GameScript::LogFormError(apItem, "cannot be added to an object's inventory", apVM, auiStackID, BSScript::ErrorLogger::Error);
            return;
        }
        if (auiCount > 0) {
            CALCED_OBJECT temp;
            temp.pObject = apItem;
            temp.iCount = auiCount;
            calcobjA.Add(temp);
        } else {
            return;
        }
        break;
    }
    apTarget->AddCalcedObjectsToInventory(calcobjA, abSilent, nullptr);
    Actor* actor = apTarget->GetFormType() == ACHR_ID ? static_cast<Actor*>(apTarget) : nullptr;
    if (actor && apTarget != DAT_1459d6fd0) {
        if (calcobjA.ForEach(Unknown1413fbbe0CheckRedress(actor)) == BSContainer::Stop) {
            SetDoorMode(reinterpret_cast<DoorOwner*>(actor), false);
        }
    }
    SendUIMessage::SendInventoryUpdateMessage(apTarget->GetHandle(), nullptr);
}
}   // namespace f4m_1413fbbe0

// @f4 0x1413fbfc0
namespace f4m_1413fbfc0 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;
class TESContainer;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void Unk030();  // 0x30
    virtual void Unk038();  // 0x38
    virtual void Unk040();  // 0x40
    virtual void Unk048();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void Unk058();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void Unk068();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void Unk080();  // 0x80
    virtual void Unk088();  // 0x88
    virtual void Unk090();  // 0x90
    virtual void Unk098();  // 0x98
    virtual void Unk0A0();  // 0xa0
    virtual void Unk0A8();  // 0xa8
    virtual void Unk0B0();  // 0xb0
    virtual void Unk0B8();  // 0xb8
    virtual void Unk0C0();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void Unk0D0();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void Unk108();  // 0x108
    virtual void Unk110();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void Unk130();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void SetDelete(bool abDeleted);  // 0x140
    virtual void Unk148();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void Unk188();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void Unk1A8();  // 0x1a8
    virtual void Unk1B0();  // 0x1b0
    virtual void Unk1B8();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual const char* GetFormEditorID() const;  // 0x1d0

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class TESObjectREFR;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    short GetCount() const;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    float Angle[4];
    float Location[4];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool RemoveInventoryRef(TESObjectREFR* apItem, TESObjectREFR* apNewContainer, bool abSilent);
    void MarkAsPickedUp();
    void AddReferenceItem(TESObjectREFR* apItem, int aiCount);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    char pad030[0x90];
    OBJ_REFR data;
    char pad0e8[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// TESObjectREFR::HasContainer  src: PC_PDB_2019 0x1404011f0
TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (ENUM_FORM_ID)
enum ENUM_FORM_ID
{
    kNONE = 0
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    // src: PC_PDB_2019 (PlayerCharacter::ScopedInventoryChangeMessageContext)
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppressMessages, bool abSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

namespace SendUIMessage
{
void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRef, const TESBoundObject* apObject);
}

class FixedLengthMemoryManagementPol;

extern const char DAT_142c4bb83[];
extern const char DAT_142da6e78[];
// The null reference handle.  src: PC_PDB_2019 (static member)
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
}

// GameScript::`anonymous namespace'::AddRefItem
// src: PC_PDB_2019 0x1413fbfc0
void FUN_1413fbfc0(TESObjectREFR* apTarget, TESObjectREFR* apItem, bool abSilent, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
    if (FUN_1404011f0(apTarget))
    {
        if (TESContainer::ContainerCanHoldType((ENUM_FORM_ID)apItem->data.pObjectReference->cFormType))
        {
            const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcurrContainer = apItem->spExtraList->GetContainerReferenceHandle();
            NiPointer<TESObjectREFR> spcurrContainer;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurrContainer, spcurrContainer);
            if (spcurrContainer != apTarget)
            {
                if (!spcurrContainer || !spcurrContainer->RemoveInventoryRef(apItem, apTarget, false))
                {
                    if (spcurrContainer && apItem->IsDeleted())
                    {
                        BSStringT<char, 1024, FixedLengthMemoryManagementPol> serror;
                        serror.SPrintF(DAT_142da6e78, spcurrContainer->GetFormEditorID(), spcurrContainer->GetFormID());
                        GameScript::LogFormError(apItem, serror.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kWarning);
                        apItem->spExtraList->SetContainerReferenceHandle(DAT_1438cce04);
                        apItem->SetDelete(false);
                    }
                    apItem->MarkAsPickedUp();
                    apTarget->AddReferenceItem(apItem, apItem->spExtraList->GetCount());
                }
                SendUIMessage::SendInventoryUpdateMessage(apTarget->GetHandle(), 0);
            }
        }
        else
        {
            GameScript::LogFormError(apItem, "cannot be put into a container", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        GameScript::LogFormError(apTarget, "is not a container", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_1413fbfc0
