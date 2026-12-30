// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14210d400  bsmenu/components/BSGFxDisplayObject.cpp:131
namespace ns_BSGFxDisplayObject_RemoveChild {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool) throw();
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value*, void*) throw();
    };

    Value() throw() : interface(0), type(0) {}

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }

    void Invoke(const char* method, Value* result, const Value* args, size_t count) throw()
    {
        interface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned type;
    union {
        void* object;
        int number;
    } data;
    void* extra;
};
}
}

struct BSGFxDisplayObject
{
    char pad0[8];
    char inner[1];
};

void Scaleform_GFx_Value_operator_assign(Scaleform::GFx::Value* value, const void* source) throw();

struct Display
{
    char pad0[8];
    Scaleform::GFx::Value root;

    void BSGFxDisplayObject_RemoveChild(const BSGFxDisplayObject& child);
};

void Display::BSGFxDisplayObject_RemoveChild(const BSGFxDisplayObject& arChildDisplayObject)
{
    Scaleform::GFx::Value gfxResult;
    Scaleform::GFx::Value gfxArgs;
    Scaleform_GFx_Value_operator_assign(&gfxArgs, arChildDisplayObject.inner);
    root.Invoke("removeChild", &gfxResult, &gfxArgs, 1);
}
}   // namespace ns_BSGFxDisplayObject_RemoveChild

// @f4 0x14210d590  bsmenu/components/BSGFxDisplayObject.cpp:115
namespace ns_BSGFxDisplayObject_dtor {
class GFxObjectInterface;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, void* value, void* object) throw();
void BSGFxDisplayObject_RemoveChild(void* owner, void* child) throw();
void BSTArray_dtor_BSGFxFunctionBase(void* self) throw();

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, object);
            interface = 0;
        }
        type = 0;
    }

private:
    bool IsManaged() const { return (type >> 6) & 1; }
    GFxObjectInterface* interface;
    uint32_t type;
    void* object;
};

struct Member
{
    ~Member() throw() { BSTArray_dtor_BSGFxFunctionBase(this); }
    char data[0x18];
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    GFxValue value;                 // 0x08
    char pad20[8];
    Member member;        // 0x28
    BSGFxDisplayObject* owner;
};

BSGFxDisplayObject::~BSGFxDisplayObject()
{
    if (owner)
        BSGFxDisplayObject_RemoveChild(owner, this);
}
}   // namespace ns_BSGFxDisplayObject_dtor
