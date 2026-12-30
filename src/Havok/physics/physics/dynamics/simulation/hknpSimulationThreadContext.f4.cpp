// Functions of Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpShapeTagCodec.h"
#include "hknpCollisionTypes.h"
#include "types/hknpSpaceSplitterData.h"

// @f4 0x14176b1e0  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:30
namespace ns_hknpSimulationThreadContext_init {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkThreadLocalBlockStreamAllocator;


struct hknpThreadSafetyCheck {
    void acquireWriteAccess();   // acquireWriteAccess
    void releaseWriteAccess();   // releaseWriteAccess
    void acquireReadAccess();   // acquireReadAccess
    void releaseReadAccess();   // releaseReadAccess
};


struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};


class hkThreadLocalBlockStreamAllocator {
public:
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator* tlAllocator, int threadIdx)
        : m_blockStreamAllocator(tlAllocator), m_numBlocks(0)
    {
        m_threadIdx = threadIdx;
    }

    hkPadSpu<int> m_threadIdx;
    hkPadSpu<hkBlockStreamAllocator*> m_blockStreamAllocator;
    hkPadSpu<int> m_numBlocks;
    char m_pad[0x58 - 0x18];
};

struct hkBlockStream {
    void hkBlockStreamBase_Stream_initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);   // initBlockStream
    char m_data[0x100];
};

struct hkBlockStreamWriter {
    void hkBlockStreamBase_Writer_setToStartOfStream(hkThreadLocalBlockStreamAllocator* allocator, hkBlockStream* blockStream);   // setToStartOfStream
    char m_data[0x28];
};

struct hkBlockStreamCommandWriter {
    hkBlockStreamCommandWriter();
    void* operator new(size_t, void* p) { return p; }
    void operator delete(void*, void*) {}

    char m_hdr[0x10];
    hkBlockStreamWriter m_writer;
};

struct hknpBodyQualityLibrary {
    char m_pad[0x20];
    char m_qualities[1];
};

struct hknpMaterialLibrary {
    char m_pad[0x28];
    const void* m_materials;
    uint32_t m_numMaterials;
};

struct hknpMotionPropertiesLibrary {
    char m_pad[0x28];
    const void* m_motionProperties;
};

struct hknpConstraintSolver {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void allocateTemps();
    virtual void solveJacobians();
    virtual void getContactSolverType();
    virtual void setup(int n, void* out);
};

struct hknpModifierManager {
    char m_pad[0x568];
    hknpConstraintSolver* m_filter;
};

struct hknpReadScope {
    hknpReadScope(hknpThreadSafetyCheck* c) : m_c(c) { m_c->acquireReadAccess(); }
    ~hknpReadScope() { m_c->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_c;
};

struct hknpWriteScope {
    hknpWriteScope(hknpThreadSafetyCheck* c) : m_c(c) { m_c->acquireWriteAccess(); }
    ~hknpWriteScope() { m_c->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_c;
};

struct hknpWorld {
    hknpModifierManager* accessModifierManager()
    {
        hknpWriteScope s(&m_threadSafetyCheck);
        return m_modifierManager;
    }
    const void* getShapeTagCodec() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_shapeTagCodec;
    }
    const hknpBodyQualityLibrary* getQualityLibrary() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_qualityLibrary;
    }
    uint32_t getNumQualities() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return 32;
    }
    const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_materialLibrary;
    }
    const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_motionPropertiesLibrary;
    }
    int getContactSolverType() const
    {
        hknpReadScope s(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_contactSolverType;
    }

    char m_pad0[0x150];
    hknpModifierManager* m_modifierManager;
    hkBlockStreamAllocator* m_blockStreamAllocator;
    char m_pad1[0x310 - 0x160];
    int m_contactSolverType;
    char m_pad2[0x5c8 - 0x314];
    hknpMaterialLibrary* m_materialLibrary;
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    hknpBodyQualityLibrary* m_qualityLibrary;
    char m_pad3[0x638 - 0x5e0];
    const void* m_shapeTagCodec;
    char m_pad4[0x690 - 0x640];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCommandGrid;

class hknpDeactivationThreadData;
class hknpSimulationThreadContext {
public:
    void init(hknpWorld* world, hknpCommandGrid* commandGrid, hkBlockStreamAllocator* tempAllocator, int threadIdx,
              bool setupCommandStreamWriter, bool useHeapMemoryForJacobians);

    hknpWorld* m_world;
    const void* m_qualities;
    uint32_t m_numQualities;
    const void* m_materials;
    uint32_t m_numMaterials;
    const void* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    const void* m_shapeTagCodec;
    int m_contactSolverType;
    char m_pad0[0x50 - 0x44];
    char m_triangleShapePrototype0[240];
    char m_triangleShapePrototype1[240];
    void* m_triangleShapePrototypes[2];
    hknpDeactivationThreadData* m_deactivationData;
    char m_pad1[0x260 - 0x240 - 8];
    hknpSpaceSplitterData* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    void* m_jacInjectors[3];
    hkBlockStream m_commandBlockStream;
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
};

// src: PC_PDB_2019 0x14176b1e0
void hknpSimulationThreadContext::init(hknpWorld* world, hknpCommandGrid* commandGrid, hkBlockStreamAllocator* tempAllocator,
                                       int threadIdx, bool setupCommandStreamWriter, bool useHeapMemoryForJacobians)
{
    m_world = world;
    m_modifierManager = world->accessModifierManager();
    m_shapeTagCodec = world->getShapeTagCodec();
    m_qualities = world->getQualityLibrary()->m_qualities;
    m_numQualities = world->getNumQualities();
    m_materials = world->getMaterialLibrary()->m_materials;
    m_numMaterials = world->getMaterialLibrary()->m_numMaterials;
    m_motionProperties = world->getMotionPropertiesLibrary()->m_motionProperties;
    m_contactSolverType = m_world->getContactSolverType();
    m_deactivationData = 0;
    m_spaceSplitterData = 0;

    void* mem = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x58);
    hkThreadLocalBlockStreamAllocator* heapAllocator = mem ? new (mem) hkThreadLocalBlockStreamAllocator(world->m_blockStreamAllocator, -1) : 0;
    m_heapAllocator = heapAllocator;
    m_tempAllocator = 0;
    if (tempAllocator) {
        if (tempAllocator == world->m_blockStreamAllocator) {
            m_tempAllocator = heapAllocator;
        } else {
            void* mem2 = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x58);
            m_tempAllocator = mem2 ? new (mem2) hkThreadLocalBlockStreamAllocator(tempAllocator, threadIdx) : 0;
        }
    }
    m_useHeapMemoryForJacobians = useHeapMemoryForJacobians;
    m_jacobianAllocator = useHeapMemoryForJacobians ? m_heapAllocator : m_tempAllocator;

    m_modifierManager->m_filter->setup(3, m_jacInjectors);
    m_commandBlockStream.hkBlockStreamBase_Stream_initBlockStream(m_heapAllocator, true);
    m_commandGrid = commandGrid;
    m_commandWriter = 0;
    if (setupCommandStreamWriter) {
        void* wmem = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x38);
        hkBlockStreamCommandWriter* w = 0;
        if (wmem)
            w = new (wmem) hkBlockStreamCommandWriter();
        m_commandWriter = w;
        w->m_writer.hkBlockStreamBase_Writer_setToStartOfStream(m_heapAllocator, &m_commandBlockStream);
    }
    m_triangleShapePrototypes[0] = m_triangleShapePrototype0;
    m_triangleShapePrototypes[1] = m_triangleShapePrototype1;
    m_heapAllocator->m_threadIdx = threadIdx;
}
}   // namespace ns_hknpSimulationThreadContext_init
