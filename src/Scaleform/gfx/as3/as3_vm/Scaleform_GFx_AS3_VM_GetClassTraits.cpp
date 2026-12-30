#include "f4_common.h"

namespace Scaleform {
namespace GFx {
class ASString;
namespace AS3 {
class VM;
class VMAppDomain;
namespace ClassTraits {
class Traits;
}
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM {
private:
    ::Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraits(::Scaleform::GFx::ASString const & name, ::Scaleform::GFx::AS3::Instances::fl::Namespace const & ns, ::Scaleform::GFx::AS3::VMAppDomain & appDomain);
};
class VMAppDomain {
public:
    ::Scaleform::GFx::AS3::ClassTraits::Traits ** GetClassTrait(::Scaleform::GFx::ASString const &, ::Scaleform::GFx::AS3::Instances::fl::Namespace const &);
};
}
}
}

uint8_t * * Scaleform_GFx_AS3_MultinameHash_Get_ASString(uint8_t *, uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1420a34e0
::Scaleform::GFx::AS3::ClassTraits::Traits * Scaleform::GFx::AS3::VM::GetClassTraits(::Scaleform::GFx::ASString const & name, ::Scaleform::GFx::AS3::Instances::fl::Namespace const & ns, ::Scaleform::GFx::AS3::VMAppDomain & appDomain)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&name;
    uint8_t * a2 = (uint8_t *)&ns;
    uint8_t * a3 = (uint8_t *)&appDomain;
    uint8_t **v1;

    if (*(uint8_t **)(a3 + 0x28) != (uint8_t *)0x0) {
        v1 = ((uint8_t * *)(((::Scaleform::GFx::AS3::VMAppDomain *)(*(uint8_t **)(a3 + 0x28)))->GetClassTrait(*(::Scaleform::GFx::ASString const *)(a1), *(::Scaleform::GFx::AS3::Instances::fl::Namespace const *)(a2))));
        if (v1 != (uint8_t **)0x0) return (::Scaleform::GFx::AS3::ClassTraits::Traits *)(*v1);
    }
    v1 = Scaleform_GFx_AS3_MultinameHash_Get_ASString((uint8_t *)(a3 + 0x30),a1,a2);
    if (v1 == (uint8_t **)0x0) {
        return (::Scaleform::GFx::AS3::ClassTraits::Traits *)((uint8_t *)0x0);
    }
    return (::Scaleform::GFx::AS3::ClassTraits::Traits *)(*v1);
}
