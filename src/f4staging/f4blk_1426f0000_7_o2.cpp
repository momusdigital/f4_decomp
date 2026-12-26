// src/f4staging/f4blk_1426f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x1426f78d0
namespace f4m_1426f78d0 {
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
template<class T> class BSTSmartPointer {public:T* pObject;T* get()const{return pObject;}};
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
namespace BSScript {
class IComplexType:public BSIntrusiveRefCounted {public:virtual ~IComplexType();};
class TypeInfo {union {unsigned __int64 uiRawType;IComplexType* pComplexType;}uData;};
class PropertyGroupInfo;
class ObjectTypeInfo:public IComplexType {
public:
    struct VariableInfo {BSFixedString name;TypeInfo type;bool isConst;};
    class UserFlagInfo {public:unsigned __int64 uiData;};
private:
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid:2;
    unsigned int bConst:1;
    unsigned int uiUserFlagCount:5;
    unsigned int uiVariableCount:10;
    unsigned int uiVariableUserFlagCount:6;
    unsigned int uiInitialValueCount:10;
    unsigned int uiPropertyCount:10;
    unsigned int uiStaticFunctionCount:9;
    unsigned int uiEmptyStateMemberFunctionCount:11;
    unsigned int uiNamedStateCount:7;
    unsigned int uiInitialState:7;
    void* pData;
    const VariableInfo* GetVariableFromIndex(unsigned int auiIndex)const;
};
// src: PC_PDB_2019 0x1426f78d0
const ObjectTypeInfo::VariableInfo* ObjectTypeInfo::GetVariableFromIndex(unsigned int auiIndex)const {
    const VariableInfo* result=0;
    unsigned int inheritedCount=0;
    const ObjectTypeInfo* parent=pParentTypeInfo.get();
    if(parent){
        for(const ObjectTypeInfo* p=parent;p && p->eLinkedValid==3;p=p->pParentTypeInfo.get())inheritedCount+=p->uiVariableCount;
    }
    if(parent && auiIndex<inheritedCount)result=parent->GetVariableFromIndex(auiIndex);
    else if(auiIndex<inheritedCount+uiVariableCount) {
        const UserFlagInfo* flags=static_cast<const UserFlagInfo*>(pData);
        const VariableInfo* variables=reinterpret_cast<const VariableInfo*>(flags+uiUserFlagCount);
        result=variables+(auiIndex-inheritedCount);
    }
    return result;
}
static_assert(sizeof(ObjectTypeInfo)==88,"Object type layout");
static_assert(sizeof(ObjectTypeInfo::VariableInfo)==24,"Variable layout");
}
}   // namespace f4m_1426f78d0

// @f4 0x1426f7970
namespace f4m_1426f7970 {
// src: PC_PDB_2019 0x1426f7970
namespace BSScript {
class IFunction {
public:
    virtual ~IFunction();
    virtual BSFixedString const* GetName() const;
    virtual void* slot02();
    virtual BSFixedString const* GetState() const;
    virtual void* slot04(); virtual void* slot05(); virtual void* slot06(); virtual void* slot07(); virtual void* slot08();
    virtual bool IsStatic() const;
};
struct FuncNode { FuncNode* next; IFunction* func; };
class ObjectTypeInfo {
public:
    char pad[0x50]; FuncNode* pData;
private:
    IFunction* FindUnlinkedFunction(bool abStatic, BSFixedString const& asState, BSFixedString const& asName) const;
};

IFunction* ObjectTypeInfo::FindUnlinkedFunction(bool abStatic, BSFixedString const& asState, BSFixedString const& asName) const
{
    IFunction* result = 0;
    FuncNode* node = pData;
    if (node) {
        while (node) {
            if (result) break;
            IFunction* f = node->func;
            if (f && f->GetName()->pData == asName.pData) {
                bool st = f->IsStatic();
                if (abStatic ? st : (!st && f->GetState()->pData == asState.pData)) {
                    result = f;
                    continue;
                }
            }
            node = node->next;
        }
    }
    return result;
}
}
}   // namespace f4m_1426f7970

// @f4 0x1426f7a30
namespace f4m_1426f7a30 {
// src: modding community, interned string handle
void FUN_141b41ca0(BSFixedString* string);
void FUN_141b41e60(BSFixedString* string);

namespace BSScript {

class IComplexType;

// src: modding community, encoded script type
class TypeInfo {
public:
    enum class RawType : uint32_t { None };

    TypeInfo() : bits(0) { rawType = RawType::None; }

    union {
        uintptr_t bits;
        RawType rawType;
        IComplexType* complexType;
    };
};

// src: RTTI, virtual interface names from the modding community
class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t index, BSFixedString& name, TypeInfo& type) const = 0;
    virtual uint32_t GetStackFrameSize() const = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;

    bool HasSameSignature(const IFunction& other) const;
};

// src: reasoned name, compares the calling convention and script types
bool IFunction::HasSameSignature(const IFunction& other) const
{
    const bool isStatic = GetIsStatic();
    uint32_t count;
    bool same = isStatic == other.GetIsStatic() &&
                (count = GetParamCount(), count == other.GetParamCount());
    for (uint32_t index = 0; same && index < GetParamCount(); ++index) {
        TypeInfo type;
        TypeInfo otherType;
        BSFixedString name;
        FUN_141b41ca0(&name);
        GetParam(index, name, type);
        other.GetParam(index, name, otherType);
        same = otherType.bits == type.bits;
        FUN_141b41e60(&name);
    }
    if (same && other.GetReturnType().bits == GetReturnType().bits) {
        return true;
    }
    return false;
}

} // namespace BSScript
}   // namespace f4m_1426f7a30

// @f4 0x1426f7ce0
namespace f4m_1426f7ce0 {
struct Target;
void FUN_140046a20(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1426f7ce0(Target** slot)
{
    FUN_140046a20(*slot);
    return 1;
}
}   // namespace f4m_1426f7ce0

// @f4 0x1426f7d00
namespace f4m_1426f7d00 {
const char* FUN_141b41fe0(void*);

int FUN_1426f7d00(void*, void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_1426f7d00

// @f4 0x1426f7d40
namespace f4m_1426f7d40 {
const char* FUN_141b41fe0(void*);

int FUN_1426f7d40(void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_1426f7d40

// @f4 0x1426f7db0
namespace f4m_1426f7db0 {
struct Item_1426f7db0 {
    char pad00[8];
    uint64_t key;  // 08
};
struct Context_1426f7db0 {
    uint64_t* key;     // 00
    void** result;     // 08
};
void FUN_14054b260(void** result, Item_1426f7db0** item);

// Takes the item when its key matches; true while nothing has been taken.
bool FUN_1426f7db0(Context_1426f7db0* context, Item_1426f7db0** item)
{
    if (*item && (*item)->key == *context->key) {
        FUN_14054b260(context->result, item);
    }
    return *context->result == 0;
}
}   // namespace f4m_1426f7db0

// @f4 0x1426f7e20
namespace f4m_1426f7e20 {
// Element data reached through the search argument.  src: reasoned from field accesses
struct MatchData
{
    uint64_t unk00;      // +0x00
    uint64_t key;        // +0x08
    uint64_t unk10;      // +0x10
    uint32_t mask;       // +0x18
};

// The search argument: a pointer to the element data.
struct SearchArg
{
    MatchData* data;     // +0x00
};

// Captured state of the search predicate.
struct SearchState
{
    bool* flag;          // +0x00  set to whether the keys matched
    uint64_t* keyPtr;    // +0x08  pointer to the key being searched for
    bool* flag2;         // +0x10  set by the secondary test
    void* arg1;          // +0x18
    void* arg2;          // +0x20
    uint8_t* bytePtr;    // +0x28
};

uint32_t FUN_1426f3240(void* a1, void* a2, uint8_t a3);

bool FUN_1426f7e20(SearchState* state, SearchArg* arg)
{
    uint64_t key = *state->keyPtr;

    *state->flag = (arg->data->key == key);

    if (*state->flag)
    {
        MatchData* data = arg->data;
        if (data->mask)
        {
            uint32_t r = FUN_1426f3240(state->arg1, state->arg2, *state->bytePtr);
            *state->flag2 = (data->mask & r) != 0;
        }
    }

    return *state->flag == 0;
}
}   // namespace f4m_1426f7e20

// @f4 0x1426f7f90
namespace f4m_1426f7f90 {
// The engine's dynamic array: the allocator's block at +0, the element count at +0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// BSScriptObjectTypeInfo sorts names case-insensitively.
static auto CompareNames = [](const BSFixedString& arA, const BSFixedString& arB) {
    return _stricmp(arA.QString(), arB.QString());
};

// src: PC_PDB_2019 0x1426f7f90
template <>
unsigned int ArrayPartitionRecursive<BSFixedString, decltype(CompareNames), BSTArrayHeapAllocator>(
    BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const decltype(CompareNames)& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    const BSFixedString& pivot = arArray[aiLowIndex];
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace f4m_1426f7f90
