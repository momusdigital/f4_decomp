#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


struct Handle_7ddcf0 {
    hkUint64 m_0;
    hkUint64 m_8;
};

struct HandleOps_7ddcf0 {
    static hkBool isValid(const Handle_7ddcf0& k) { return k.m_0 != (hkUint64)-1; }
};

struct Val_7ddcf0 {
    void* m_ptr;
    const hkClass* m_class;
    hkUint64 m_extra;
};

struct Target_7ddcf0 {
    char pad_00[0x20];
    hkPointerMap<void*, const char*> m_types;
    char pad_30[0x68];
    hkArray<hkVariant> m_postFinish;
};

struct Obj_7ddcf0 {
    char pad_00[0x38];
    hkMapBase<Handle_7ddcf0, Val_7ddcf0, HandleOps_7ddcf0> m_map;

    void registerObjects(Target_7ddcf0* target) const;
};

void Obj_7ddcf0::registerObjects(Target_7ddcf0* trackedData) const {
    typedef hkMapBase<Handle_7ddcf0, Val_7ddcf0, HandleOps_7ddcf0>::Iterator Iterator;
    for (Iterator it = m_map.getIterator(); m_map.isValid(it); it = m_map.getNext(it)) {
        Val_7ddcf0 info = m_map.getValue(it);
        trackedData->m_types.insert(info.m_ptr, info.m_class->getName());
        if (info.m_class->getAttribute("hk.PostFinish")) {
            hkVariant v;
            v.m_object = info.m_ptr;
            v.m_class = info.m_class;
            trackedData->m_postFinish.pushBack(v);
        }
    }
}
