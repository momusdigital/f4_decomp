#include "f4_common.h"

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

class Class;

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_ClassTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Class object, coercing it to that type first.  src: PC_PDB_2019 0x14215d300
template <>
void Convert<Class*, Value>(VM& vm, Class*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_ClassTI, v, from);
    to = static_cast<Class*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
