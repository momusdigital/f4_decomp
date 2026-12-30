// Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_MakeObject: allocate an ExtensionContext, build it, and hand it to an AS3 value.
#include "f4_common.h"

extern void* Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

// A reference-counted AS3 object header.
class RefCounted {
public:
    uint8_t unk_00[0x18];
    int32_t refCount;  // 0x18
};

// The root table reached from the AS3 virtual machine.
class Global {
public:
    RefCounted* pObjects;  // 0x00
};

class VM {
public:
    uint8_t unk_00[0x10];
    Global* pGlobal;  // 0x10
};

class Traits {
public:
    void* Alloc() const;

    uint8_t unk_00[0x80];
    VM* pVM;  // 0x80
};

namespace InstanceTraits {

class Traits : public Scaleform::GFx::AS3::Traits {};

}  // namespace InstanceTraits

class Value {
public:
    void Pick(Object* object);
};

namespace Instances {
namespace fl_events {

class EventDispatcher {
protected:
    EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits& traits);
};

}  // namespace fl_events
}  // namespace Instances

namespace InstanceTraits {
namespace fl_external {

// The extension context of flash.external; its base is the AS3 EventDispatcher.
class ExtensionContext : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    void* vtable;                          // 0x00
    uint8_t unk_08[0x20];
    Scaleform::GFx::AS3::Traits* pTraits;  // 0x28
    uint8_t unk_30[0x28];
    Scaleform::GFx::AS3::RefCounted* pProto;  // 0x58
    Scaleform::GFx::AS3::RefCounted* pCtor;   // 0x60

    ExtensionContext(Scaleform::GFx::AS3::InstanceTraits::Traits& traits)
        : EventDispatcher(traits)
    {
        vtable = &Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;
        Scaleform::GFx::AS3::RefCounted* proto = pTraits->pVM->pGlobal->pObjects;
        pProto = proto;
        proto->refCount++;
        Scaleform::GFx::AS3::RefCounted* ctor = pTraits->pVM->pGlobal->pObjects;
        pCtor = ctor;
        ctor->refCount++;
    }
};

}  // namespace fl_external
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_MakeObject(void* self,
                   Scaleform::GFx::AS3::Value* result,
                   Scaleform::GFx::AS3::InstanceTraits::Traits* t)
{
    Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext* context =
        new (t->Alloc()) Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext(*t);
    result->Pick((Scaleform::GFx::AS3::Object*)context);
}
