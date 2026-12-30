#include "f4_common.h"

namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
};

template <class T>
class Point3 {
public:
    T x;
    T y;
    T z;

    Point3() {}
    Point3(T px, T py, T pz) : x(px), y(py), z(pz) {}
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace GFx {

class DisplayObjectBase {
public:
    Render::Point3<float> GlobalToLocal3D(const Render::Point<float>& pt) const;
};

class DisplayObject : public DisplayObjectBase {
};

namespace AS3 {

class Object;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    union {
        double VNumber;
        Object* VObject;
    } value;
    void* Pad18;

    Value() : Flags(0), Bonus(0) {}
    Value(double v) : Flags(4), Bonus(0) { value.VNumber = v; }

    ~Value() {
        if ((int)(Flags & 0x1F) > kThunk) {
            if ((uint8_t)(Flags >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr<T>& SetPtr(T* p);
};

class Class {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false) = 0;
};

class VM {
public:
    uint8_t pad00[0x3b0];
    Class* pVector3DClass;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

namespace Instances {

namespace fl {
class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};
} // namespace fl

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t pad40[0x18];
};
} // namespace fl_events

namespace fl_geom {
class Point : public fl::Object {
public:
    double x;
    double y;
};

class Vector3D : public fl::Object {
};
} // namespace fl_geom

namespace fl_display {
class LoaderInfo;

class DisplayObject : public fl_events::EventDispatcher {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void* pReleaseProxy;

    void globalToLocal3D(SPtr<fl_geom::Vector3D>& result, fl_geom::Point* point);
};
} // namespace fl_display

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14225d640
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal3D(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* point)
{
    Render::Point<float> ptIn((float)(point->x * 20.0), (float)(point->y * 20.0));
    Render::Point3<float> r;
    r = pDispObj.pObject->GlobalToLocal3D(ptIn);

    Value params[3] = {
        Value((double)(r.x * 0.05f)),
        Value((double)(r.y * 0.05f)),
        Value((double)(r.z * 0.05f))
    };

    Value res;
    pTraits->pVM->pVector3DClass->Construct(res, 3, params, true);
    result.SetPtr((Instances::fl_geom::Vector3D*)res.value.VObject);
}
