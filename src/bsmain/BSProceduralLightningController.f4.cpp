// Functions of bsmain/BSProceduralLightningController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <intrin.h>
#include <math.h>
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiInterpolator.h"
#include "types/BSDynamicTriShape.h"
#include "types/NiInterpController.h"
#include "types/NiShadeProperty.h"
#include "types/NiTimeController.h"

// @f4 0x141cf5700  bsmain/BSProceduralLightningController.cpp:194
namespace ns_BSProceduralLightningController_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class BSProceduralLightningTasklet;
struct BSProceduralGeomEvent;

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};


class NiInterpController : public NiTimeController {
protected:
    NiInterpController();
};

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSProceduralGeometry {
namespace Lightning {

// The PDB places this member at +0xb0 after an 8-byte member at +0xa0: the type is 16-byte aligned.
class __declspec(align(16)) Instance {
public:
    Instance();

    uint32_t uiBranchCount;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float fStartX;
    float fStartY;
    float fStartZ;
    uint32_t unk3c;
    bool bDirty;
    void* unk48;
    BSTArrayHeapAllocator branchAllocator;
    BSTArrayBase branchBase;
};

struct GenerationParams {
    GenerationParams() : uiSeed(0), usBranches(0) {}

    uint32_t uiSeed;
    uint16_t usBranches;
};

struct ProcessParams {
    ProcessParams()
        : pData(0), uiFlags(0), fScaleX(1.0f), fOffset(0.0f), fScaleY(1.0f),
          bAnimate(false), bMutate(false), bFade(false), bVisible(true) {}

    void* pData;
    uint32_t uiFlags;
    float fScaleX;
    float fOffset;
    float fScaleY;
    bool bAnimate;
    bool bMutate;
    bool bFade;
    bool bVisible;
};

}
}

class BSProceduralLightningController : public NiInterpController, public BSTEventSource<BSProceduralGeomEvent> {
public:
    BSProceduralLightningController();
    virtual ~BSProceduralLightningController();

    NiPointer<BSDynamicTriShape> spShape;
    BSProceduralGeometry::Lightning::Instance LightningInstance;
    NiPointer<NiShadeProperty> spShaderProperty;
    NiPointer<NiInterpolator> InterpolatorA[9];
    BSProceduralGeometry::Lightning::GenerationParams GenParams;
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;
    BSProceduralLightningTasklet* pTasklet;
    bool bPreviousGenerationVal;
    bool bPreviousMutationVal;
};

// src: PC_PDB_2019 0x141cf5700
BSProceduralLightningController::BSProceduralLightningController()
    : pTasklet(0), bPreviousGenerationVal(false), bPreviousMutationVal(false) {
}
}   // namespace ns_BSProceduralLightningController_ctor

// @f4 0x141cf5830  bsmain/BSProceduralLightningController.cpp:198
namespace ns_BSProceduralLightningController_dtor {
// BSTArray base destructors, not yet declared in the shared header.
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);




template <class T>
class BSTArray {
public:
    ~BSTArray()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }

    BSTArrayHeapAllocator heap;  // +0x00
    BSTArrayBase base;           // +0x10
};

class BSProceduralGeomEvent;

template <class Event>
class BSTEventSource {
public:
    ~BSTEventSource();

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t LightningInstance_Resources_Normals_Ptr;
    uint64_t unk50;
};



class BSProceduralLightningTasklet {
public:
    virtual ~BSProceduralLightningTasklet();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    uint64_t pNext;
    uint64_t pOwner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t LightningInstance_Resources_Verts_Ptr;
    uint64_t LightningInstance_Resources_TexCoords_Ptr;
    uint64_t LightningInstance_Resources_pTriIndices;
    uint64_t LightningInstance_Resources_VertColors_Ptr;
    uint64_t LightningInstance_Resources_Normals_Ptr;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t LightningInstance_Branches_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t spShape_m_pObject;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t unkb8;
    volatile long iRefCount;  // +0xbc
};

namespace BSProceduralGeometry {
class Geometry {
public:
    ~Geometry() { Clear(); }
    void Clear();

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    bool bDirty;  // +0x40
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint32_t unk44;
    uint64_t LightningInstance_Resources_Normals_Ptr;
};

namespace Lightning {
class Instance : public Geometry {
public:
    BSTArray<void*> Segments;  // +0x50
    uint64_t unk68;
};

struct GenerationParams {
    uint64_t unk0;
};

struct ProcessParams {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
};
}  // namespace Lightning
}  // namespace BSProceduralGeometry

class BSProceduralLightningController : public NiInterpController, public BSTEventSource<BSProceduralGeomEvent> {
public:
    virtual ~BSProceduralLightningController();

    NiPointer<BSDynamicTriShape> spShape;                          // +0xa0
    uint64_t unka8;
    BSProceduralGeometry::Lightning::Instance LightningInstance;   // +0xb0
    NiPointer<NiShadeProperty> spShaderProperty;                   // +0x120
    NiPointer<NiInterpolator> InterpolatorA[9];                    // +0x128
    BSProceduralGeometry::Lightning::GenerationParams GenParams;   // +0x170
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;     // +0x178
    BSProceduralLightningTasklet* pTasklet;                        // +0x198
    bool bPreviousGenerationVal;                                   // +0x1a0
    bool bPreviousMutationVal;                                     // +0x1a1
};

// src: PC_PDB_2019 0x141cf5830
BSProceduralLightningController::~BSProceduralLightningController()
{
    if (pTasklet) {
        pTasklet->DecRef();
        pTasklet = 0;
    }
    LightningInstance.bDirty = true;
    LightningInstance.Clear();
}
}   // namespace ns_BSProceduralLightningController_dtor

// @f4 0x141cf6c40
namespace ns_BSProceduralLightningTasklet_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSProceduralGeometry
{
    class Geometry
    {
    public:
        ~Geometry() { Clear(); }
        void Clear();

        char pad00[0x50];
    };

    namespace Lightning
    {
        struct Segment;

        class Instance : public Geometry
        {
        public:
            LocalBSTArray<Segment> Segments;   // 0x50
            char pad68[8];
        };

        struct GenerationParams { void* p; };
        struct ProcessParams { char pad[0x1c]; };
    }
}




class BSTaskJobber
{
public:
    class Task
    {
    public:
        virtual ~Task();
        char pad08[0x18];
    };
};

class __declspec(novtable) BSProceduralLightningTasklet : public BSTaskJobber::Task
{
public:
    virtual ~BSProceduralLightningTasklet();

    BSProceduralGeometry::Lightning::Instance LightningInstance;        // 0x20
    NiPointer<BSDynamicTriShape> spShape;                               // 0x90
    BSProceduralGeometry::Lightning::GenerationParams GenParams;        // 0x98
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;          // 0xa0
    unsigned int uiRefCount;                                            // 0xbc
    bool bComplete;                                                     // 0xc0
};

// src: PC_PDB_2019 0x141cf6c40
BSProceduralLightningTasklet::~BSProceduralLightningTasklet()
{
}
}   // namespace ns_BSProceduralLightningTasklet_dtor

// @f4 0x141cf7500  bsmain/BSProceduralLightningController.cpp:89
namespace ns_BSProceduralLightningTasklet_Process {
typedef uint64_t vfunc_t(...);

class BSDynamicTriShape;
class BSProceduralLightningTasklet;
namespace BSProceduralGeometry {
class Geometry;
namespace Lightning {
struct GenerationParams;
class Instance;
struct ProcessParams;
}
}
namespace BSProceduralGeometry { BSDynamicTriShape * CreateDynamicTriShape(BSProceduralGeometry::Geometry &); }
namespace BSProceduralGeometry { namespace Lightning { bool CreateInstance(BSProceduralGeometry::Lightning::GenerationParams const &, BSProceduralGeometry::Lightning::Instance &); }}
namespace BSProceduralGeometry { namespace Lightning { void Process(BSProceduralGeometry::Lightning::ProcessParams const &, BSProceduralGeometry::Lightning::Instance &); }}
class BSProceduralLightningTasklet {
public:
    virtual void Process();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_20(uint8_t * v4, uint8_t * v6)
{
    uint32_t count = _InterlockedDecrement((long *)&*v6);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
    }
    return count;
}

// src: PC_PDB_2019 0x141cf7500
void BSProceduralLightningTasklet::Process()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    int interlockedExchangeAdd;
    uint8_t *v4;
    bool v5;
    uint8_t *v6;

    MemoryContextScope ctx0(0x5c);
    v1 = self + 0xbc;
    interlockedExchangeAdd = _InterlockedExchangeAdd((long *)&*v1, 1);
    if ((2 < interlockedExchangeAdd + 1U) && (v5 = BSProceduralGeometry::Lightning::CreateInstance(*(BSProceduralGeometry::Lightning::GenerationParams const *)((uint8_t *)(self + 0x98)), *(BSProceduralGeometry::Lightning::Instance *)((uint8_t *)(self + 0x20))), v5)) {
        BSProceduralGeometry::Lightning::Process(*(BSProceduralGeometry::Lightning::ProcessParams const *)((uint8_t *)(self + 0xa0)), *(BSProceduralGeometry::Lightning::Instance *)((uint8_t *)(self + 0x20)));
        v6 = ((uint8_t *)(BSProceduralGeometry::CreateDynamicTriShape(*(BSProceduralGeometry::Geometry *)((uint8_t *)(self + 0x20)))));
        v4 = *(uint8_t **)(self + 0x90);
        if (v4 != v6) {
            if (v6 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v6 + 8));
            }
            *(uint8_t **)(self + 0x90) = v6;
            if (v4 != (uint8_t *)0x0) {
                v6 = v4 + 8;
                decref_20(v4, v6);
            }
        }
    }
    self[0xc0] = (uint8_t)0x1;
    v1 = self + 0xbc;
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)self))(self,1);
    }
    v1 = self + 0xbc;
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)self))(self,1);
    }
    return;
}
}   // namespace ns_BSProceduralLightningTasklet_Process
