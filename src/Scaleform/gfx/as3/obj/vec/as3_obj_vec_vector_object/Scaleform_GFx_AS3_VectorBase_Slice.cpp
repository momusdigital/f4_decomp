#include "f4_common.h"
#include <new>

extern void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
extern void* Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

}}
namespace GFx {
struct ASStringNode {
    void* pData;
    void* pLower;
    unsigned __int64 Size;
    long RefCount;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eSecurityError = 0x466 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowSecurityError(const Error& e) throw();
};
}}
struct ArrayDefaultPolicy;
template <class T, int N> struct AllocatorDH;
template <class T, class A, class P>
class ArrayDataDH {
public:
    void PushBack(const T& v) throw();
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
typedef ::Scaleform::ArrayDataDH<Value, ::Scaleform::AllocatorDH<Value, 2>, ::Scaleform::ArrayDefaultPolicy> ArrayDataValue;
class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_object : public fl::Object {
public:
    __forceinline Vector_object(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(const Value& v) throw()
    {
        if (V.Fixed) {
            VM* vm = (VM*)V.pClass;
            vm->ThrowSecurityError(VM::Error(VM::eSecurityError, *vm));
        }
        if (!V.Fixed)
            ((ArrayDataValue*)&V.pData)->PushBack(v);
    }
    VectorBase<Value> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void Scaleform_GFx_AS3_Value_Pick_Object(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b43d0
void VectorBase<Value>::Slice<Instances::fl_vec::Vector_object>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_object& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_object* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_object(*traits);
    else
        vec = 0;
    Scaleform_GFx_AS3_Value_Pick_Object(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
