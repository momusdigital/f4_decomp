// Functions of Havok/common/serialize/util/hkLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"
#include "types/hkClass.h"

// @f4 0x1417486a0  Havok/common/serialize/util/hkLoader.cpp:17
namespace ns_hkLoader_dtor {
// src: PC_PDB_2019 0x1417486a0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    virtual void vfn20();
    virtual void vfn28();

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void setSize(int32_t n) {
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int32_t cap2 = cap * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, n < cap2 ? cap2 : n, static_cast<int>(sizeof(T)));
        }
        m_size = n;
    }

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkLoader : public hkReferencedObject {
public:
    virtual ~hkLoader();
    hkPodArray<hkReferencedObject*> m_loadedData; // +0x10
};

hkLoader::~hkLoader() {
    for (int32_t i = 0; i < m_loadedData.m_size; ++i) {
        hkReferencedObject* obj = m_loadedData.m_data[i];
        if (obj->m_referenceCount == 1) {
            obj->vfn28();
        }
    }
    for (int32_t i = 0; i < m_loadedData.m_size; ++i) {
        m_loadedData.m_data[i]->removeReference();
    }
    m_loadedData.setSize(0);
}
}   // namespace ns_hkLoader_dtor

// @f4 0x1417489c0  Havok/common/serialize/util/hkLoader.cpp:81
class hkTypeInfoRegistry;
class hkResource {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getName() = 0;
    virtual void callDestructors() = 0;
    virtual void getImportsExports() = 0;
    virtual void* getContentsWithRegistry(const char* className, const hkTypeInfoRegistry* reg) const = 0;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        hkStringPtr defaultMessage;
        ErrorDetails() : id(0) {}
    };
    struct LoadOptions {
        int m_0;
        void* m_8;
        const hkTypeInfoRegistry* m_typeInfoRegistry;
        LoadOptions() : m_0(0), m_8(0), m_typeInfoRegistry(0) {}
    };
    hkResource* load(hkStreamReader* stream, ErrorDetails* details, LoadOptions options);
}

struct Obj {
    char pad[0x10];
    hkArray<hkResource*> m_resources;

    void* hkLoader_load_hkStreamReader_hkClass_hkTypeInfoRegistry(hkStreamReader* stream, const hkClass* expectedClass, const hkTypeInfoRegistry* reg);
};

void* Obj::hkLoader_load_hkStreamReader_hkClass_hkTypeInfoRegistry(hkStreamReader* stream, const hkClass* expectedClass, const hkTypeInfoRegistry* reg) {
    hkSerializeUtil::ErrorDetails err;
    hkSerializeUtil::LoadOptions opts;
    opts.m_typeInfoRegistry = reg;
    hkResource* res = hkSerializeUtil::load(stream, &err, opts);
    if (!res) {
        return 0;
    }
    void* obj = res->getContentsWithRegistry(expectedClass->getName(), reg);
    if (obj) {
        m_resources.pushBack(res);
    }
    return obj;
}
