// Functions of Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x14174fb40  Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager.cpp:68
namespace ns_hknpShapeManager_dtor {
// src: PC_PDB_2019 0x14174fb40

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    char f00[0x58];
    hkMemoryAllocator* m_heap; // 0x58
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hknpShapeManager {
public:
    struct MutableShapeInfo {
        char d[0x28];
        ~MutableShapeInfo();
    };

    hkArray<MutableShapeInfo*> m_a00; // 0x00
    hkArray<MutableShapeInfo*> m_a10; // 0x10

    ~hknpShapeManager();
};

hknpShapeManager::~hknpShapeManager() {
    int n0 = m_a00.m_size;
    for (int i = 0; i < n0; ++i) {
        MutableShapeInfo* p = m_a00.m_data[i];
        if (p) {
            p->~MutableShapeInfo();
            hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            router->m_heap->blockFree(p, 0x28);
        }
    }
    int n1 = m_a10.m_size;
    for (int i = 0; i < n1; ++i) {
        MutableShapeInfo* p = m_a10.m_data[i];
        if (p) {
            p->~MutableShapeInfo();
            hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            router->m_heap->blockFree(p, 0x28);
        }
    }
}
}   // namespace ns_hknpShapeManager_dtor

// @f4 0x14174fc90  Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager.cpp:81
namespace ns_hknpShapeManager_registerBodyWithMutableShape {


class hknpShapeManager {
public:
    struct MutableShapeInfo {
        explicit MutableShapeInfo(hknpShapeManager* manager);
        void init(const hknpShape* shape);
        void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        hknpShapeManager* m_manager;
        const hknpShape* m_shape;
        hkArray<hknpBodyId> m_bodyIds;
        void* m_next;
    };

    void registerBodyWithMutableShape(hknpBody& body);

private:
    int findMutableShape(const hknpShape* shape) const
    {
        const int numShapes = m_mutableShapes.getSize();
        for (int i = 0; i < numShapes; ++i) {
            if (m_mutableShapes[i]->m_shape == shape)
                return i;
        }
        return -1;
    }

    hkArray<MutableShapeInfo*> m_mutableShapes;
    hkArray<MutableShapeInfo*> m_freeMutableShapes;
};

// src: PC_PDB_2019 0x14174fc90
void hknpShapeManager::registerBodyWithMutableShape(hknpBody& body)
{
    int index = findMutableShape(body.m_shape);
    if (index == -1) {
        index = m_mutableShapes.getSize();
        if (m_freeMutableShapes.isEmpty()) {
            MutableShapeInfo* info = new MutableShapeInfo(this);
            m_mutableShapes.pushBack(info);
        } else {
            m_mutableShapes.pushBack(m_freeMutableShapes.back());
            m_freeMutableShapes.popBack();
        }
        m_mutableShapes[index]->init(body.m_shape);
    }
    m_mutableShapes[index]->m_bodyIds.pushBack(body.m_id);
}
}   // namespace ns_hknpShapeManager_registerBodyWithMutableShape
