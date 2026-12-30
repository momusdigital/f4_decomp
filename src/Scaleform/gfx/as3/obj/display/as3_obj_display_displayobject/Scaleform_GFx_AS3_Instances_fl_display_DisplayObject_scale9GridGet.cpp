#include "f4_common.h"

namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};
}

namespace GFx {
class DisplayObjectBase {
public:
    Render::Rect<float> GetScale9Grid() const;
};

namespace AS3 {
class Class;
class CheckResult;
class Multiname;
class Object;
class Value;
class AbsoluteIndex;
namespace Instances { namespace fl { class XMLList; } }

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType { kUndefined = 0, kNumber = 4, kLastPrimitive = 9, KindMask = 0x1f };
    enum { WeakRefShift = 9 };

    unsigned Flags;
    void* pWeakProxy;
    union Payload {
        double Number;
        Object* pObject;
        struct {
            void* pFunction;
            Object* pReceiver;
        } Closure;

        Payload() {}
        explicit Payload(double number) : Number(number) {}
    } Data;

    void ReleaseWeakRef();

public:
    Value() : Flags(kUndefined), pWeakProxy(nullptr) {}
    Value(double number) : Flags(kNumber), pWeakProxy(nullptr), Data(number) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return Data.pObject; }
};

template <int Stat> class RefCountCollector;
template <int Stat> class RefCountBaseGC {
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>* collector, VisitChild visit) const;
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual void Finalize_GC();

private:
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrevious;
    mutable unsigned RefCount;

    void ReleaseInternal() const;
};
typedef RefCountBaseGC<328> GASRefCountBase;

class VM {
    unsigned char vmState[0x398];
    Class* ClassRectangle;

public:
    Class& GetClassRectangle() const { return *ClassRectangle; }
};

class Traits {
    unsigned char traitState[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

class Object : public GASRefCountBase {
public:
    virtual CheckResult SetProperty(const Multiname& name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex index, Value& value);
    virtual bool HasProperty(const Multiname& name, bool checkPrototype);
    virtual void GetDescendants(Instances::fl::XMLList& result, const Multiname& name);
    virtual CheckResult DeleteProperty(const Multiname& name);
    virtual void Call(const Value& thisValue, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);

protected:
    VM& GetVM() const { return pTraits->GetVM(); }

private:
    struct DynAttrsTable;
    struct UserDataHolder;
    Traits* pTraits;
    DynAttrsTable* DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Class : public Object {
public:
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
};

template <class T> class SPtr {
    T* pObject;

public:
    SPtr& SetPtr(T* object);

    void Clear()
    {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

namespace Instances {
namespace fl { class Object : public AS3::Object {}; }
namespace fl_geom { class Rectangle : public fl::Object {}; }
namespace fl_display {
class DisplayObject : public fl::Object {
    unsigned char instanceState[0x20];
    DisplayObjectBase* pDispObj;

public:
    void scale9GridGet(SPtr<fl_geom::Rectangle>& result);
};

// src: PC_PDB_2019 0x1422624c0
void DisplayObject::scale9GridGet(SPtr<fl_geom::Rectangle>& result)
{
    if (!pDispObj->GetScale9Grid().IsEmpty()) {
        const Render::Rect<float> s9g = pDispObj->GetScale9Grid();
        const float pixelsPerTwip = 0.05f;
        Value params[4] = {
            s9g.x1 * pixelsPerTwip,
            s9g.y1 * pixelsPerTwip,
            s9g.Width() * pixelsPerTwip,
            s9g.Height() * pixelsPerTwip
        };
        Value r;
        GetVM().GetClassRectangle().Construct(r, 4, params, true);
        result.SetPtr(static_cast<fl_geom::Rectangle*>(r.GetObject()));
    } else {
        result.Clear();
    }
}
}
}
}
}
}
