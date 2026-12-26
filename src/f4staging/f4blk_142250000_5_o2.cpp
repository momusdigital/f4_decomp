// src/f4staging/f4blk_142250000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142255060
namespace f4m_142255060 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char reserved[0x18];
    unsigned long RefCount;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() {}
    CheckResult(bool value) : Result(value) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    bool Result;
};

// Q14: Reserve pointer-sized storage for a returned check result.
struct CheckResultBuffer
{
    CheckResult result;
    unsigned char storage[7];
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    union FirstValue
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* pointer;
    };

    union SecondValue
    {
        void* pTraits;
    };

    struct ValueStruct
    {
        FirstValue _1;
        SecondValue _2;
    };

    union ValueUnion
    {
        ValueStruct VS;
        unsigned __int64 words[2];
    };

    unsigned long Flags;
    unsigned long reserved;
    Extra Bonus;
    ValueUnion value;

    Value() : Flags(0) { Bonus.pWeakProxy = nullptr; }
    inline ~Value();
};

namespace ClassTraits {
struct Traits {};
}

class VM
{
public:
    struct Error
    {
        unsigned __int64 reserved;
        struct MessageType
        {
            GFx::ASStringNode* pNode;
        } Message;
    };
};

struct ArrayBase
{
    void* reserved;
    bool Fixed;
    unsigned char padding[7];
    VM* VMRef;
};

struct ArrayData
{
    unsigned long* Data;
    unsigned __int64 Size;
    unsigned __int64 allocatedSize;
    unsigned __int64 reserved;
};

struct Array
{
    ArrayData Data;
};

template <typename Element>
class VectorBase;

template <>
class VectorBase<unsigned long> : public ArrayBase
{
public:
    Array ValueA;

    CheckResult Set(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};

}}
}

extern "C" {
Scaleform::GFx::AS3::VM::Error* FUN_14205fb80(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
void FUN_1420d87c0(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
void FUN_1421aca00(Scaleform::GFx::ASStringNode* node);
void FUN_1420c6b30(Scaleform::GFx::AS3::Value* value);
void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);
void FUN_14219c7b0(Scaleform::GFx::AS3::ArrayData* data, unsigned long size);
Scaleform::GFx::AS3::CheckResult* FUN_1422c07e0(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result);
Scaleform::GFx::AS3::CheckResult* FUN_1422c05e0(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::ClassTraits::Traits* traits, const Scaleform::GFx::AS3::Value* value, Scaleform::GFx::AS3::Value* converted);
}

inline Scaleform::GFx::AS3::Value::~Value()
{
    // Q14: Preserve the signed value-kind and shifted weak-reference tests.
    if (static_cast<int>(Flags & 0x1F) > 9)
    {
        unsigned char weakFlags = static_cast<unsigned char>(Flags >> 9);
        if (weakFlags & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

// src: PC_PDB_2019 0x142255060
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<unsigned long>::Set(
    unsigned long ind,
    const Scaleform::GFx::AS3::Value& v,
    const Scaleform::GFx::AS3::ClassTraits::Traits& tr)
{
    using namespace Scaleform::GFx::AS3;

    unsigned long elementIndex = ind;
    VM::Error error;
    if (Fixed && elementIndex >= static_cast<unsigned long>(ValueA.Data.Size))
    {
        VM* vm = VMRef;
        VM::Error* errorResult = FUN_14205fb80(&error, 1125, vm);
        FUN_1420d87c0(vm, errorResult);
        ASStringNode* messageNode = error.Message.pNode;
        if (--messageNode->RefCount == 0)
            FUN_1421aca00(messageNode);
        return false;
    }

    {
        unsigned long size = static_cast<unsigned long>(ValueA.Data.Size);
        if (static_cast<unsigned long>(elementIndex) > size)
        {
            VM* vm = VMRef;
            VM::Error* errorResult = FUN_14205fb80(&error, 1125, vm);
            FUN_1420d87c0(vm, errorResult);
            ASStringNode* messageNode = error.Message.pNode;
            if (--messageNode->RefCount == 0)
                FUN_1421aca00(messageNode);
            return false;
        }

        CheckResultBuffer checkResult;
        if (static_cast<unsigned long>(elementIndex) == size)
        {
            unsigned __int64 newSize = elementIndex + 1;
            if (FUN_1422c07e0(this, &checkResult.result)->Result)
            {
                unsigned __int64 currentSize = ValueA.Data.Size;
                FUN_14219c7b0(&ValueA.Data, static_cast<unsigned long>(newSize));
                for (; currentSize < newSize; ValueA.Data.Data[currentSize - 1] = 0)
                    ++currentSize;
            }
            else
            {
                return false;
            }
        }

        Value converted;
        if (!FUN_1422c05e0(this, &checkResult.result, &tr, &v, &converted)->Result)
        {
            return false;
        }
        ValueA.Data.Data[elementIndex] = converted.value.VS._1.VInt;
        return true;
    }
}
}   // namespace f4m_142255060

// @f4 0x1422551d0
namespace f4m_1422551d0 {
// addr: 0x1422551d0
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ)

struct ASStringNode_1422551d0
{
    char pad00[0x18];
    uint32_t refCount;
};

void FUN_1421aca00(ASStringNode_1422551d0* node);

struct Holder_1422551d0
{
    char pad00[0x40];
    uint32_t value;
    uint32_t unk44;
    ASStringNode_1422551d0* current;
};

void FUN_1422551d0(Holder_1422551d0* self, uint32_t value, ASStringNode_1422551d0** source)
{
    self->value = value;
    ASStringNode_1422551d0* rdi = *source;
    ++rdi->refCount;
    ASStringNode_1422551d0* rcx = self->current;
    if (--rcx->refCount == 0)
    {
        FUN_1421aca00(rcx);
    }
    self->current = rdi;
}
}   // namespace f4m_1422551d0

// @f4 0x142255210
namespace f4m_142255210 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringManager;

struct StringNode
{
    uint64_t length;
    uint8_t unknown008[4];
    char text[1];
};

struct ASStringNode
{
    uint8_t unknown000[8];
    ASStringManager* manager;
    uint8_t unknown010[8];
    int32_t refCount;

    void ReleaseNode();
};

struct ASStringManager
{
    ASStringNode* CreateStringNode(const char* text, uint64_t length);
};

}}

namespace Scaleform { namespace GFx { namespace MovieDataDef {

struct FrameLabelInfo
{
    Scaleform::GFx::StringNode* name;
    uint8_t unknown008[8];
    uint32_t frameNum;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct FrameLabel
{
    uint8_t unknown000[0x40];
    uint32_t frameNum;
    uint8_t unknown044[4];
    Scaleform::GFx::ASStringNode* labelName;
};

}}}}}

void FUN_142255210(Scaleform::GFx::AS3::Instances::fl_display::FrameLabel* object,
                   unsigned long frame,
                   const Scaleform::GFx::MovieDataDef::FrameLabelInfo* info)
{
    object->frameNum = info->frameNum - frame + 1;

    const Scaleform::GFx::StringNode* nameNode =
        (const Scaleform::GFx::StringNode*)((uintptr_t)info->name & ~(uintptr_t)3);
    const char* text = nameNode->text;
    uint64_t length = nameNode->length & 0x7fffffffffffffffULL;

    Scaleform::GFx::ASStringNode* oldNode = object->labelName;
    Scaleform::GFx::ASStringManager* manager = oldNode->manager;
    Scaleform::GFx::ASStringNode* replacement = manager->CreateStringNode(text, length);
    ++replacement->refCount;

    Scaleform::GFx::ASStringNode* previous = object->labelName;
    if (--previous->refCount == 0)
    {
        previous->ReleaseNode();
        object->labelName = replacement;
    }
    else
        object->labelName = replacement;
}
}   // namespace f4m_142255210

// @f4 0x142255760
namespace f4m_142255760 {
struct RefCounted_142255760 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct Holder_142255760 {
    char unk00[0x48];
    RefCounted_142255760* item;   
};

void FUN_14210ecb0(RefCounted_142255760* item);

void FUN_142255760(Holder_142255760* holder, RefCounted_142255760* item)
{
    if (item != 0)
        ++item->refCount;

    RefCounted_142255760* old = holder->item;
    if (old != 0)
        FUN_14210ecb0(old);

    holder->item = item;
}
}   // namespace f4m_142255760

// @f4 0x1422557c0
namespace f4m_1422557c0 {
// src: PC_PDB_2019 0x1422557c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

class CheckResult
{
public:
    unsigned char m_ok;   // 0x00
};

class ClassTraits
{
public:
    class Traits
    {
    };
};

template<class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

namespace Instances
{
namespace fl_vec
{

class VectorCommon
{
private:
    __int64 m_unknown00[8];   // 0x00 - 0x3f
};

class Vector_uint : public VectorCommon, public VectorBase<unsigned long>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_uint::Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr)
{
    return VectorBase<unsigned long>::Set(ind, cons, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422557c0

// @f4 0x1422557f0
namespace f4m_1422557f0 {
// src: PC_PDB_2019 0x1422557f0

class DisplayObject {
public:
    char m_pad[8];
    long m_refCount;
};

class ActionEntry;

extern void FUN_14210ecb0(void* object);
extern void FUN_1420d18b0(void* object, void* value);
extern void FUN_1420c6b30(void* value);
extern void FUN_1420c6890(void* value);
extern void FUN_14210ec90(void* object);

class EntryValue {
public:
    unsigned int m_type;
    char m_rest[0x1c];

    void SetUndefined();
};

inline void EntryValue::SetUndefined() {
    if (static_cast<int>(m_type & 0x1f) > 9) {
        if (static_cast<unsigned char>(m_type >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
    m_type &= ~0x1fu;
}

class LoadInitPtr {
public:
    void* m_object;

    void SetNull();
};

inline void LoadInitPtr::SetNull() {
    if (m_object)
        FUN_14210ec90(m_object);
    m_object = 0;
}

class ActionEntry {
public:
    ActionEntry* pNextEntry;
    int Type;
    char m_pad0[4];
    DisplayObject* pCharacter;
    void* pAS3Obj;
    char m_eventId[0x18];
    EntryValue Function;
    void (*CFunction)(ActionEntry const&);
    LoadInitPtr pNLoadInitCL;
};

void FUN_1422557f0(ActionEntry* self, DisplayObject* pcharacter, void* pas3,
    void (*func)(ActionEntry const&)) {
    self->Type = 3;
    if (pcharacter)
        pcharacter->m_refCount++;
    if (self->pCharacter)
        FUN_14210ecb0(self->pCharacter);
    self->pCharacter = pcharacter;
    FUN_1420d18b0(&self->pAS3Obj, pas3);
    self->CFunction = func;
    self->Function.SetUndefined();
    self->pNLoadInitCL.SetNull();
}
}   // namespace f4m_1422557f0

// @f4 0x1422558a0
namespace f4m_1422558a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const throw()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<RefCountBaseGC*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const throw();
};

class VM;
template <class T> class SPtr;

class VMAppDomain : public RefCountBaseGC<328>
{
public:
    char pad2[0x40 - 0x24];
    SPtr<VMAppDomain> AddNewChild(VM& vm) throw();
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other) throw();
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const throw();
};


namespace Instances {
namespace fl_system {
class ApplicationDomain
{
public:
    char pad[0x40];
    SPtr<VMAppDomain> VMDomain;
};
}
namespace fl_display {

struct VMHolder { char pad[0x80]; VM* pVM; };

class LoaderInfo
{
public:
    char pad[0x28];
    VMHolder* pHolder;
    char pad2[0x70 - 0x30];
    SPtr<VMAppDomain> AppDomain;
    void SetAppDomain(fl_system::ApplicationDomain* appDomain) throw();
};

// src: PC_PDB_2019 0x1422558a0
void LoaderInfo::SetAppDomain(fl_system::ApplicationDomain* appDomain) throw()
{
    if (appDomain)
    {
        AppDomain.SetPtr(appDomain->VMDomain.pObject);
    }
    else
    {
        VM& vm = *pHolder->pVM;
        AppDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    }
}
}
}
}
}
}
}   // namespace f4m_1422558a0

// @f4 0x142255950
namespace f4m_142255950 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_142255950(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    apArg1->m40 = apArg2;
}
}   // namespace f4m_142255950

// @f4 0x142255a10
namespace f4m_142255a10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_142255bf0(void*, void*);

void FUN_142255a10(Object2* apArg1, Object* apArg2)
{
    FUN_142255bf0(&apArg1->m58, apArg2->m78);
}
}   // namespace f4m_142255a10

// @f4 0x142255a20
namespace f4m_142255a20 {
extern void FUN_1420c6790(uint64_t);
extern void FUN_142255bf0(uint64_t);

void FUN_142255a20(uint64_t argument1)
{
  if (argument1 != 0) {
    *(uint32_t *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142255bf0((uint64_t)(argument1 + 0x58));
  if (((argument1 == 0) || ((argument1 & 1) != 0)) || ((*(uint32_t *)(argument1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(argument1 + 0x20) = *(uint32_t *)(argument1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142255a20

// @f4 0x142255af0
namespace f4m_142255af0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255af0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255af0

// @f4 0x142255b70
namespace f4m_142255b70 {
void FUN_1420c6790(void);

uint64_t* FUN_142255b70(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255b70

// @f4 0x142255bf0
namespace f4m_142255bf0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255bf0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255bf0

// @f4 0x142255c70
namespace f4m_142255c70 {
void FUN_1420c6790(void);

uint64_t* FUN_142255c70(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255c70

// @f4 0x142255cf0
namespace f4m_142255cf0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255cf0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255cf0

// @f4 0x142255d70
namespace f4m_142255d70 {
void FUN_1420c6790(void);

uint64_t* FUN_142255d70(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255d70

// @f4 0x142255df0
namespace f4m_142255df0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255df0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255df0

// @f4 0x142255e70
namespace f4m_142255e70 {
void FUN_1420c6790(void);

uint64_t* FUN_142255e70(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255e70

// @f4 0x142255ef0
namespace f4m_142255ef0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255ef0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255ef0

// @f4 0x142255f70
namespace f4m_142255f70 {
void FUN_1420c6790(void);

uint64_t* FUN_142255f70(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255f70

// @f4 0x142255ff0
namespace f4m_142255ff0 {
void FUN_1420c6790(void);

uint64_t* FUN_142255ff0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255ff0
