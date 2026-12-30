// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <emmintrin.h>
#include <stdint.h>
#include "shared/DispatchView.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x14026b180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Simulation_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Simulation_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Simulation_lambda_3917b636_operator_call

// @f4 0x14026b1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Simulation_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Simulation_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Simulation_lambda_4b841932_operator_call

// @f4 0x14026b780  shared/nvflex/simulation.cpp:161
namespace ns_NVFlex_Simulation_dtor {
struct FlexSolver;
struct FlexContainer;
extern "C" void flexFree(void *);
extern "C" void flexExtDestroyContainer(FlexContainer *);
extern "C" void flexDestroySolver(FlexSolver *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void destroy() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct FlexStorage {
  void *data;
  unsigned capacity;
  void NVFlex_PinnedArrayAllocator_Deallocate();
};
struct FlexArray : FlexStorage, BSTArrayBase {
  void destroy() {
    if (data) {
      NVFlex_PinnedArrayAllocator_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct GeometryCache {
  char storage[0x1b8];
  void NVFlex_CollisionGeometryCache_dtor();
};
struct ParticleState {
  char state[0x50];
  void BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_dtor();
};
struct FlexSimulation {
  ~FlexSimulation();
  FlexSolver *solver;
  FlexContainer *container;
  char solverSettings[0x188];
  HeapArray particles, instances, assets;
  FlexArray rigidOffsets, rigidIndices, rigidCoefficients, rigidPositions,
      rigidNormals, rotations, translations;
  HeapArray shapes, shapeIndices, shapeMaterials, shapeFlags;
  unsigned long long shapeState;
  HeapArray constraints;
  FlexArray constraintsBuffer;
  ParticleState particleState;
  NiRefObject *scene;
  char simulationState[0x208];
  GeometryCache collisionGeometry;
  void *lowerBound, *upperBound;
};
// src: paired solver and container construction and release
FlexSimulation::~FlexSimulation() {
  flexFree(lowerBound);
  flexFree(upperBound);
  if (container) {
    flexExtDestroyContainer(container);
    container = 0;
  }
  if (solver) {
    flexDestroySolver(solver);
    solver = 0;
  }
  collisionGeometry.NVFlex_CollisionGeometryCache_dtor();
  NiRefObject *object = scene;
  if (object)
    object->release();
  particleState.BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_dtor();
  constraintsBuffer.destroy();
  constraints.destroy();
  shapeFlags.destroy();
  shapeMaterials.destroy();
  shapeIndices.destroy();
  shapes.destroy();
  translations.destroy();
  rotations.destroy();
  rigidNormals.destroy();
  rigidPositions.destroy();
  rigidCoefficients.destroy();
  rigidIndices.destroy();
  rigidOffsets.destroy();
  assets.destroy();
  instances.destroy();
  particles.destroy();
}
}   // namespace ns_NVFlex_Simulation_dtor

// @f4 0x14026baf0  shared/nvflex/simulation.cpp:178
namespace ns_NVFlex_Simulation_beginAddDebris {
// NVFlex_Simulation_beginAddDebris: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct DebrisRenderer {
    uint64_t unk00;  // 00

    void NVFlex_DebrisRenderer_BeginUpdateDebris();
};

struct Simulation {
    uint64_t solver;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    DebrisRenderer* inner;  // 370

    void NVFlex_Simulation_beginAddDebris();
};

void Simulation::NVFlex_Simulation_beginAddDebris()
{
    inner->NVFlex_DebrisRenderer_BeginUpdateDebris();
}
}   // namespace ns_NVFlex_Simulation_beginAddDebris

// @f4 0x14026c040  shared/nvflex/simulation.cpp:242
namespace ns_NVFlex_Simulation_endAddDebris {
// NVFlex_Simulation_endAddDebris: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct DebrisRenderer {
    uint64_t unk00;  // 00

    void NVFlex_DebrisRenderer_EndUpdateDebris();
};

struct Simulation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t predictBoundsCallback_mFunction;  // 158
    uint64_t predictBoundsCallback_mSolverData;  // 160
    uint64_t predictBoundsCallback_mUserData;  // 168
    uint64_t unk170;  // 170
    uint64_t predictBoundsCallback_mHostAnswer;  // 178
    uint64_t predictBoundsCallback_mDeviceAnswer;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t newParticles_pBuffer;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t rigidCoefficients_pBuffer;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t rigidLocalPositions_pBuffer;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t rigidDebrisIds_pBuffer;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t rigidRotations_pBuffer;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t rigidTranslations_pBuffer;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t rigidRotationsPrev_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    DebrisRenderer* inner;  // 370

    void NVFlex_Simulation_endAddDebris();
};

void Simulation::NVFlex_Simulation_endAddDebris()
{
    inner->NVFlex_DebrisRenderer_EndUpdateDebris();
}
}   // namespace ns_NVFlex_Simulation_endAddDebris

// @f4 0x14026c2b0  shared/nvflex/simulation.cpp:267
namespace ns_NVFlex_Simulation_computeBounds_hkAabb {
extern float fBS2HkScaleSC_Simulation;


__declspec(align(16)) struct Point4 {
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct Point4Pair {
    Point4 first;
    Point4 second;
};

struct Simulation {
    uint8_t unk00[0x738];
    NiPoint3* unk738;
    NiPoint3* unk740;
    void computeBounds(Point4Pair* result);
};

void Simulation::computeBounds(Point4Pair* aabb)
{
    float scale = fBS2HkScaleSC_Simulation;

    NiPoint3* first = unk738;
    Point4Pair hkLower;
    hkLower.first.x = scale * first->x;
    hkLower.first.y = scale * first->y;
    hkLower.first.z = scale * first->z;
    hkLower.first.w = 0.0f;

    NiPoint3* second = unk740;
    hkLower.second.x = scale * second->x;
    hkLower.second.y = scale * second->y;
    hkLower.second.z = scale * second->z;
    hkLower.second.w = 0.0f;

    *aabb = hkLower;
}
}   // namespace ns_NVFlex_Simulation_computeBounds_hkAabb

// @f4 0x14026c710  shared/nvflex/simulation.cpp:658
void NVFlex_Simulation_updateInstances();

void NVFlex_Simulation_finalize(void)
{
    NVFlex_Simulation_updateInstances();
    return;
}

// @f4 0x14026d0e0  shared/nvflex/simulation.cpp:478
namespace ns_NVFlex_Simulation_updateForceFields {
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

namespace NVFlex {

// The block of a pinned array.  src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
class PinnedArrayAllocator {
public:
    void* pBuffer;
    uint32_t uiAllocSize;
};

}

// A BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    NVFlex::PinnedArrayAllocator* allocator;
};

// How a force field pushes.  src: PC_PDB_2019 FlexForceExtMode
enum FlexForceExtMode {
    eFlexExtModeForce = 0,
    eFlexExtModeImpulse = 1,
    eFlexExtModeVelocityChange = 2
};

// A force field as the solver takes it.  src: PC_PDB_2019 FlexExtForceField
struct FlexExtForceField {
    float mPosition[3];
    float mRadius;
    float mStrengthMin;
    float mStrengthMax;
    float mBias[3];
    FlexForceExtMode mMode;
    bool mLinearFalloff;
};

// The engine's dynamic array of trivial items.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class Unknown_Array {
public:
    T& operator[](uint32_t index) { return allocator.pBuffer[index]; }

    void Clear()
    {
        if (allocator.pBuffer) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.pBuffer, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.pBuffer) + index) T(item);
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_HeapArray {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace NVFlex {

// src: PC_PDB_2019 NVFlex::Simulation
class Simulation {
public:
    // A push from an explosion that fades over its lifetime.  src: PC_PDB_2019 NVFlex::Simulation::Explosion
    struct Explosion {
        float age;
        float lifetime;
        NiPoint3 position;
        float radius;
        float strengthMin;
        float strengthMax;
        float bias;
    };

private:
    void updateForceFields(float dt);

public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    Unknown_HeapArray<Explosion> explosions;
    Unknown_Array<FlexExtForceField, PinnedArrayAllocator> forceFields;
};

// Turns the live explosions into force fields and ages them, dropping those past their lifetime.
// src: PC_PDB_2019 0x14026d0e0
void Simulation::updateForceFields(float dt)
{
    forceFields.Clear();
    for (uint32_t i = 0; i < explosions.base.size;) {
        const Explosion& explosion = explosions[i];
        FlexExtForceField f;
        f.mPosition[0] = explosion.position.x;
        f.mPosition[1] = explosion.position.y;
        f.mPosition[2] = explosion.position.z;
        f.mRadius = explosion.radius;
        f.mBias[0] = 0.0f;
        f.mBias[1] = 0.0f;
        f.mBias[2] = explosion.bias;
        f.mStrengthMin = explosion.strengthMin;
        f.mStrengthMax = explosion.strengthMax;
        f.mLinearFalloff = true;
        f.mMode = eFlexExtModeImpulse;
        forceFields.Add(f);
        explosions[i].age += dt;
        if (!(explosions[i].lifetime >= explosions[i].age)) {
            explosions.RemoveAt(i);
        } else {
            ++i;
        }
    }
}

}
}   // namespace ns_NVFlex_Simulation_updateForceFields

// @f4 0x14026df40  shared/nvflex/simulation.cpp:600
namespace ns_NVFlex_Simulation_tick {
struct Simulation;
struct GlobalData;
struct GlobalData
{
    uint8_t pad0[0x700];
    float m700;
    float m704;
    float m708;
};

struct Simulation
{
    void* m0;
    void* m8;
    uint8_t pad10[0x184];
    float m194;
    uint8_t pad198[0x48];
    void* m1e0;
    uint8_t pad1e8[0x10];
    void* m1f8;
    uint8_t pad200[0x10];
    void* m210;
    uint8_t pad218[0x8];
    int m220;
    uint8_t pad224[0x4];
    void* m228;
    uint8_t pad230[0x28];
    void* m258;
    uint8_t pad260[0x10];
    void* m270;
    uint8_t pad278[0x90];
    void* m308;
    uint8_t pad310[0x8];
    int m318;
    uint8_t pad31c[0x14];
    int m330;
    uint8_t pad334[0xc];
    void* m340;
    void* m348;
    void* m350;
    void* m358;
    int m360;
    uint8_t pad364[0x21c];
    unsigned char m580;
    uint8_t pad581[0x1b7];
    NiPoint3* simLower;
    NiPoint3* simUpper;
    void tick(float dt);
};

extern void* pPlayer_2;
extern float NVFlex_maxSpeed;
void NVFlex_CollisionGeometryCache_TrimTriangleMeshes(void*);
void NVFlex_Timer_NVFlex_timer_CPU_ctor(void*, const char*);
void NVFlex_Timer_NVFlex_timer_CPU_dtor(void*);
extern "C" {
void flexSetParticles(void*, void*, int, int);
void flexSetVelocities(void*, void*, int, int);
void flexSetPhases(void*, void*, int, int);
void flexSetActive(void*, void*, int, int);
void flexSetRigids(void*, void*, void*, void*, void*, void*, void*, void*, int, int);
void flexExtSetForceFields(void*, void*, int, int);
void flexUpdateSolver(void*, float, int, int);
void flexGetParticles(void*, void*, int, int);
void flexGetVelocities(void*, void*, int, int);
void flexGetBounds(void*, void*, void*, int);
void flexGetRigidTransforms(void*, void*, void*, int);
void flexSetFence();
void flexWaitFence();
}

void Simulation::tick(float dt)
{
    unsigned char t[24];
    unsigned char t2[24];
    NVFlex_Timer_NVFlex_timer_CPU_ctor(t, "tick");
    flexSetParticles(m0, m340, m360, 2);
    flexSetVelocities(m0, m350, m360, 2);
    flexSetPhases(m0, m348, m360, 2);
    flexSetActive(m0, m358, m360, 2);
    if (m220) {
        flexSetRigids(m0, m1e0, m1f8, m228, nullptr, m210, m258, m270, m220, 2);
    } else {
        flexSetRigids(m0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0, 2);
    }
    if (m318) {
        flexExtSetForceFields(m8, m308, m318, 2);
    } else {
        flexExtSetForceFields(m8, nullptr, 0, 2);
    }
    flexUpdateSolver(m0, dt, 2, 0);
    flexGetParticles(m0, m340, m360, 2);
    flexGetVelocities(m0, m350, m360, 2);
    flexGetBounds(m0, simLower, simUpper, 2);
    if (m330) {
        flexGetRigidTransforms(m0, m258, m270, 2);
    }
    NVFlex_Timer_NVFlex_timer_CPU_ctor(t2, "waitTime");
    flexSetFence();
    flexWaitFence();
    NVFlex_CollisionGeometryCache_TrimTriangleMeshes(&m580);
    NVFlex_Timer_NVFlex_timer_CPU_dtor(t2);
    if (m360 == 0) {
        GlobalData* g = (GlobalData*)pPlayer_2;
        NiPoint3* u = simUpper;
        u->x = g->m700;
        u->y = g->m704;
        u->z = g->m708;
        NiPoint3* l = simLower;
        l->x = u->x;
        l->y = u->y;
        l->z = u->z;
    }
    NiPoint3* l = simLower;
    float margin = NVFlex_maxSpeed * m194;
    l->x -= margin;
    l->y -= margin;
    l->z -= margin;
    NiPoint3* u = simUpper;
    u->x = margin + u->x;
    u->y = margin + u->y;
    u->z = margin + u->z;
    NVFlex_Timer_NVFlex_timer_CPU_dtor(t);
}
}   // namespace ns_NVFlex_Simulation_tick

// @f4 0x14026e220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Simulation_lambda_18722f28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Simulation_lambda_18722f28_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Simulation_lambda_18722f28_operator_call

// @f4 0x14026e2a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Simulation_lambda_3b62c54d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Simulation_lambda_3b62c54d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Simulation_lambda_3b62c54d_operator_call

// @f4 0x14026e330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Simulation_lambda_5fd29bf4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Simulation_lambda_5fd29bf4_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Simulation_lambda_5fd29bf4_operator_call

// @f4 0x14026e380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Simulation_lambda_5fd29bf4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Simulation_lambda_5fd29bf4_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Simulation_lambda_5fd29bf4_helper_func_cdecl

// @f4 0x14026e400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Simulation_lambda_b50b026b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Simulation_lambda_b50b026b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Simulation_lambda_b50b026b_operator_call

// @f4 0x14026e420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Simulation_lambda_b50b026b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Simulation_lambda_b50b026b_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Simulation_lambda_b50b026b_helper_func_cdecl

// @f4 0x14026e490  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Simulation_Explosion {
// src: PC_PDB_2019 0x14026e490
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Explosion const&>
// (Shared/NVFlex/Simulation.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

namespace NVFlex {
namespace Simulation {
struct Explosion {
    float age;
    float lifetime;
    NiPoint3 position;
    float radius;
    float strengthMin;
    float strengthMax;
    float bias;
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::Simulation::Explosion&>(unsigned int, unsigned int, const NVFlex::Simulation::Explosion&);
}   // namespace ns_BSTArray_ConstructItems_Simulation_Explosion

// @f4 0x14026e6d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Instance {
// BSTArray_ConstructItems_Simulation: placement-copy loop of the NVFlex::Simulation::Instance array (heap allocator)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiAVObject {
    void* vtbl;
    unsigned int uiRefCount;
};

struct NiAVObjectPtr {
    NiAVObject* m_pObject;
    NiAVObjectPtr(const NiAVObjectPtr& o) : m_pObject(o.m_pObject)
    {
        NiAVObject* p = o.m_pObject;
        if (p)
            _InterlockedIncrement((long*)&p->uiRefCount);
        m_pObject = p;
    }
};

namespace NVFlex {
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct DebrisTemplate;
namespace Simulation {
struct Instance {
    Quaternion rotation;
    NiPoint3 translation;
    int group;
    int particleOffset;
    int sleepCounter;
    float lifetime;
    NiAVObjectPtr node;
    DebrisTemplate* debris;
};
}
}

class InstanceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ConstructItems_Simulation(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0);
};

void InstanceArray::BSTArray_ConstructItems_Simulation(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0)
{
    NVFlex::Simulation::Instance* p = static_cast<NVFlex::Simulation::Instance*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) NVFlex::Simulation::Instance(aP0);
        ++p;
    }
}
}   // namespace ns_BSTArray_ConstructItems_Instance

// @f4 0x14026e770  bscore/BSTArray.inl:1352
struct ValueArray
{
    uint32_t* elements;
};

void BSTArray_hknpBodyId_BSTArrayHeapAllocator_ConstructItems_hknpBodyId(ValueArray* object, uint32_t index, uint32_t count, const uint32_t& value)
{
    uint32_t* entry = object->elements + index;
    if (count == 0)
        return;
    uint64_t remaining = count;
    do
    {
        if (entry != NULL)
            *entry = value;
        ++entry;
    } while (--remaining != 0);
}

// @f4 0x14026e7a0  Havok/common/base/math/vector/sse/hksseintvector.inl:343
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void hkIntVector_load_4(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}

// @f4 0x14026e7b0  Havok/common/base/math/vector/sse/hksseintvector.inl:477
// src: reasoned - stores the first component of a packed double vector.
void StoreFirstDouble(const __m128d* value, double* output)
{
    __m128d components = *value;
    _mm_store_sd(output, components);
}

// @f4 0x14026e7c0  Havok/common/base/math/vector/sse/hksseintvector.inl:477
// Copies the 16-byte-aligned 128-bit value pointed to by the first argument onto the second.
void hkIntVector_store_4(const __m128i* src, __m128i* dst)
{
    *dst = *src;
}

// @f4 0x14026e7d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_int_BSTArrayHeapAllocator_ctor_Simulation {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_ctor_Simulation

// @f4 0x14026e7f0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_uint {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_uint(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e860  bscore/BSTArray.inl:43
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_Simulation {
void BSTArrayBase_ctor(void*);

void* BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_Simulation(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_ctor_Simulation

// @f4 0x14026e890  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_float_NVFlex_PinnedArrayAllocator_ctor(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_ctor

// @f4 0x14026e8c0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_ctor {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_ctor(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e930  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_CollisionObjectInfo_BSTArrayHeapAllocator_ctor

// @f4 0x14026e950  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_ctor

// @f4 0x14026e970  bscore/BSTArray.inl:43
namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_ctor(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_ctor

// @f4 0x14026e9a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_ctor

// @f4 0x14026e9c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_ctor

// @f4 0x14026e9e0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_uint {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_uint(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ea50  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_Simulation {
void BSTArrayBase_ctor(void*);

void* BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_Simulation(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_ctor_Simulation

// @f4 0x14026ea80  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_ctor {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_ctor(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 12);
    return storage;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eaf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hknpBodyId_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_ctor

// @f4 0x14026eb10  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_uint {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_uint(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 12);
    return storage;
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eb80  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_Simulation {
void BSTArrayBase_ctor(void*);

void* BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_Simulation(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ctor_Simulation

// @f4 0x14026ebb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_ctor {
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

// A heap-allocated BSTArray: the allocator block, then the element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* BSTArray_NiPoint4_BSTArrayHeapAllocator_ctor();
};

// Constructs the allocator, then the element count.
HeapArray* HeapArray::BSTArray_NiPoint4_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_ctor

// @f4 0x14026ebd0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_ctor {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_ctor(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ef60  shared/nvflex/CollisionGeometryCache.h:98
namespace ns_NVFlex_CollisionGeometryCache_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern uint32_t BSTScatterTableKernel_deadbeef_hknpBodyId_uint;
extern uint32_t BSTScatterTableKernel_deadbeef_ShapeRef;
extern uint32_t BSTScatterTableKernel_deadbeef_CachedShape;

namespace NVFlex {

class PinnedArrayAllocator : public BSTArrayHeapAllocator {
public:
    PinnedArrayAllocator()
    {
        data = 0;
        capacity = 0;
    }
};

struct HeapArray {
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <uint32_t ItemSize, uint32_t Reserve>
struct PinnedArray {
    PinnedArray()
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<PinnedArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, Reserve, ItemSize);
    }

    PinnedArrayAllocator allocator;
    BSTArrayBase base;
};

struct MapTable {
    MapTable() : entries(0) {}

    void* entries;
};

struct HashMap {
    HashMap(uint32_t* end) : capacity(0), freeCount(0), good(0) { sentinel = end; }

    char pad00[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    uint32_t* sentinel;
    uint64_t pad20;
    MapTable table;
};

class CollisionGeometryCache {
public:
    CollisionGeometryCache();

    HeapArray objectInfoArray;
    HashMap objectMap;
    HashMap meshMap;
    HashMap meshUsage;
    PinnedArray<12, 0> triangleIndices;
    PinnedArray<12, 0> triangleVertices;
    PinnedArray<16, 0x8000> shapeGeometries;
    PinnedArray<4, 0x1000> shapeFlags;
    PinnedArray<4, 0x1000> shapeOffsets;
    PinnedArray<16, 0x1000> shapeAabbMins;
    PinnedArray<16, 0x1000> shapeAabbMaxs;
    PinnedArray<16, 0x1000> shapePositions;
    PinnedArray<16, 0x1000> shapeRotations;
    PinnedArray<16, 0x1000> shapePrevPositions;
    PinnedArray<16, 0x1000> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x14026ef60
CollisionGeometryCache::CollisionGeometryCache()
    : objectMap(&BSTScatterTableKernel_deadbeef_hknpBodyId_uint), meshMap(&BSTScatterTableKernel_deadbeef_ShapeRef), meshUsage(&BSTScatterTableKernel_deadbeef_CachedShape), updateCounter(0)
{
}

}
}   // namespace ns_NVFlex_CollisionGeometryCache_ctor

// @f4 0x14026f410  bscore/BSTArray.inl:155
namespace ns_BSTArray_int_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IntArray::BSTArray_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_dtor

// @f4 0x14026f450  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_float_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14026f480  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_dtor {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_Simulation_ExplosionArray::BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_dtor

// @f4 0x14026f4c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_dtor {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_dtor

// @f4 0x14026f4f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_dtor {


class NVFlex
{
public:
    class Simulation
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct Instance
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            NiPointer<NiRefObject> unk30;
            uint64_t unk38;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14026f4f0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_dtor

// @f4 0x14026f570  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_dtor {
struct NVFlex_Quaternion;  // NVFlex::Quaternion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_QuaternionArray::BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_dtor

// @f4 0x14026f5b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_dtor {
struct HknpBodyId;  // hknpBodyId
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_hknpBodyId_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpBodyIdArray::BSTArray_hknpBodyId_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_dtor

// @f4 0x14026f5f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_dtor {
struct NiPoint4;  // NiPoint4
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPoint4_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint4Array::BSTArray_NiPoint4_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_dtor

// @f4 0x14026f680  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisRenderer_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x14026f6c0
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NVFlex_Simulation_Instance_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value101;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value201;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value261;
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value321;
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    const uint32_t value441 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value441;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value621;
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value681;
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value741;
    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value801 == value841)) {
        if (!(value841 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value841;
        if (!(value801 == 0)) {
            const uint32_t atomicValue1111 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value801)->value));
            if (!(atomicValue1111 != 0)) {
                const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(value801);
                reinterpret_cast<DispatchInterface_78*>(value801)->Invoke();
            }
        }
    }
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value1231;
    return arg1;
}

// @f4 0x14026f8e0
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_NVFlex {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_NVFlex(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_NVFlex

// @f4 0x14026f930
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NVFlex_Simulation_Instance_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* NVFlex_Simulation_Instance_scalar_deleting_dtor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x30);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NVFlex_Simulation_Instance_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14026f9b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_Add {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x14026f9b0
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_Add

// @f4 0x14026fa50  bscore/BSTArray.inl:584
namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_Add {
// Appends a copy of a force field to an array kept in pinned memory.

namespace NVFlex {

// A BSTArray block in memory pinned for the Flex solver.  src: RTTI (class key)
class PinnedArrayAllocator {
public:
    // src: PC_PDB_2019 0x14026ad40
    bool Allocate(uint32_t count, uint32_t itemSize);

    void* data;
    uint32_t capacity;
};

}

// A force field applied to Flex particles.  src: PC_PDB_2019 (class name)
struct FlexExtForceField {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t mRadius;
    uint32_t mStrengthMin;
    uint32_t mStrengthMax;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t mMode;
    uint32_t unk28;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

// src: PC_PDB_2019 0x14026fa50
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFF) {
        new (static_cast<T*>(this->data) + index) T(aValue);
    }
    return index;
}

template uint32_t BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Add(const FlexExtForceField& item);
}   // namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14026faf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Add {
uint64_t BSTArray_ConstructItems_Simulation(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Add(uint64_t self, uint64_t aValue)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((self + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_Simulation(self, callResult571, 1, aValue);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Add

// @f4 0x14026fb60  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_hknpBodyId_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}

// @f4 0x14026fbc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Simulation_Explosion {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_ExplosionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Simulation_Explosion

// @f4 0x14026fc00  bscore/BSTArray.inl:731
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

uint64_t BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_AddUninitialized(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((self + 16), reinterpret_cast<uintptr_t>(&localState1), value1, 0x2c);
    return callResult1;
}

// @f4 0x14026fc40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Simulation_Instance {
struct NVFlex_Simulation_Instance;  // NVFlex::Simulation::Instance

// BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>
struct NVFlex_Simulation_InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_InstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::Simulation::Instance) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Simulation_Instance

// @f4 0x14026fc80  bscore/BSTArray.inl:731
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_AddUninitialized {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpBodyId) */);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14026fcc0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Allocate {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Allocate()
{
    NVFlex_PinnedArrayAllocator_Allocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Allocate

// @f4 0x14026fcd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_int_BSTArrayHeapAllocator_Clear {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IntArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_Clear

// @f4 0x14026fd00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_float_NVFlex_PinnedArrayAllocator_Clear(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14026fd30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_Clear {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_Simulation_ExplosionArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_Clear

// @f4 0x14026fd60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_Clear {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_Clear(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_Clear

// @f4 0x14026fd90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Clear {
struct NVFlexQuaternion
{
    float x;
    float y;
    float z;
    float w;
};

// Scene object whose reference count sits after the vtable; the second virtual
// slot drops a reference. // src: PDB 1.10.155
class NiAVObject
{
public:
    virtual void FirstVirtual() {}
    virtual void Release() {}
    long uiRefCount; // 0x08
};

struct NiPointer
{
    NiAVObject* pObject; // 0x00
};

// One vertex-simulation instance, 0x40 bytes; the node pointer sits at 0x30. // src: PDB 1.10.155
struct NVFlexSimulationInstance
{
    NVFlexQuaternion rotation; // 0x00
    NiPoint3 translation;      // 0x10
    int group;                 // 0x1c
    int particleOffset;        // 0x20
    int sleepCounter;          // 0x24
    float lifetime;            // 0x28
    NiPointer node;            // 0x30
    void* debris;              // 0x38
};

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct NVFlexInstanceArray
{
    NVFlexSimulationInstance* pBuffer; // 0x00
    unsigned __int64 reserved;         // 0x08
    unsigned int iSize;                // 0x10
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
void BSTArrayHeapAllocator_Deallocate(NVFlexInstanceArray* apArray);

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Clear(NVFlexInstanceArray* this_, bool abFreeMemory)
{
    NVFlexSimulationInstance* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                NiAVObject* pObject = pBuffer->node.pObject;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->Release();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_Clear

// @f4 0x14026fe10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_Clear {
struct NVFlex_Quaternion;  // NVFlex::Quaternion

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_QuaternionArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_Clear

// @f4 0x14026fe40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_Clear {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HknpBodyIdArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_Clear

// @f4 0x14026fe70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_Clear {
struct NiPoint4;  // NiPoint4

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint4Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_Clear

// @f4 0x140270000  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_int_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140270010  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_float_NVFlex_PinnedArrayAllocator_ConstructDefaultItems()
{
}

// @f4 0x140270020  bscore/BSTArray.inl:1313
struct Entry
{
    uint64_t value0;
    uint64_t value1;
    uint8_t unknown010[0x20];
    uint64_t value30;
    uint8_t unknown038[8];
};

struct EntryArray
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_NVFlex(EntryArray* object, uint32_t start, uint32_t count)
{
    Entry* entry = &object->entries[start];
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->value0 = zero;
                entry->value1 = zero;
                entry->value30 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}

// @f4 0x140270050  bscore/BSTArray.inl:1313
// A 16-byte entry of the table.  src: reasoned name
struct TableEntry {
    const void* first;   // 0x00
    const void* second;  // 0x08
};

// The table owning the entries: the base pointer at +0x08.  src: reasoned name
struct EntryTable {
    TableEntry* entries;  // 0x00
};

// Clears the two pointers of each of the count entries starting at the given index.
// src: reasoned name
void BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_ConstructDefaultItems(EntryTable* self, uint32_t index, uint32_t count)
{
    TableEntry* entry = &self->entries[index];
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (entry != NULL) {
                entry->first = NULL;
                entry->second = NULL;
            }
            ++entry;
        } while (--remaining);
    }
}

// @f4 0x140270080  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_NiPoint3_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x140270090  bscore/BSTArray.inl:1313
// Empty no-op stub.
void __stdcall BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_ConstructDefaultItems() {}

// @f4 0x1402700a0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_NiPoint4_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x1402700b0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Deallocate {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Deallocate()
{
    NVFlex_PinnedArrayAllocator_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Deallocate

// @f4 0x1402700c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_int_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1402700d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_float_NVFlex_PinnedArrayAllocator_DestructItems()
{
}

// @f4 0x1402700e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1402700f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_FlexExtForceField_NVFlex_PinnedArrayAllocator_DestructItems()
{
}

// @f4 0x140270100  bscore/BSTArray.inl:1452
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    RefCountedObject* object;
    void* unk38;
};

struct SlotOwner
{
    Slot* slots;
};

void BSTArray_NVFlex_Simulation_Instance_BSTArrayHeapAllocator_DestructItems(SlotOwner* owner, uint32_t index, uint32_t count)
{
    Slot* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}

// @f4 0x140270190  bscore/BSTArray.inl:1486
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayFor4ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0x4);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_InitialReserve

// @f4 0x1402701d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_FlexCollisionGeometry {
extern const char BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_FlexCollisionGeometry(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_FlexCollisionGeometry

// @f4 0x140270210  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_InitialReserve

// @f4 0x140270250  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0xc);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_NVFlex_PinnedArrayAllocator_InitialReserve

// @f4 0x140270290  bscore/BSTArray.inl:1486
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

uint64_t BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_InitialReserve(uint64_t self, uint64_t aiReserveSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve((self + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(aiReserveSize), 12);
    return callResult1;
}

// @f4 0x1402702d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_InitialReserve

// @f4 0x140270310  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_MoveItems {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NVFlex_Simulation_ExplosionArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace ns_BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_MoveItems

// @f4 0x140270340  sdk/nvidia/include/flexext.h:418
struct FlexExtSmoothTimeStepper
{
    float mData[128];
    int mCount;
    float mMaxDt;

    float Pull() const;
};

// src: PC_PDB_2019 0x140270340
float FlexExtSmoothTimeStepper::Pull() const
{
    int count = mCount < 128 ? mCount : 128;
    if (count == 0)
        return 0.0f;

    float sum = 0.0f;
    for (int i = 0; i < count; ++i)
        sum += mData[i];

    return sum / count;
}

// @f4 0x1402703d0  sdk/nvidia/include/flexext.h:410
struct SampleBuffer
{
    void FlexExtSmoothTimeStepper_Push(float value);

    float samples[128];     // 0x000
    int32_t count;          // 0x200
    float maximum;          // 0x204
};

void SampleBuffer::FlexExtSmoothTimeStepper_Push(float value)
{
    int index = count % 128;
    if (value >= maximum)
        value = maximum;
    samples[index] = value;
    ++count;
}

// @f4 0x140270410  bshavok/bhkCollisionFilter.h:98
struct CFilter
{
    uint32_t CFilter_QNoCollision() const;

    uint32_t unkBits : 14; // 0x00
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t CFilter::CFilter_QNoCollision() const
{
    return flag;
}

// @f4 0x140270420  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CachedShape {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_CachedShape[];

void* BSTScatterTableKernel_QTerminatorAddr_CachedShape()
{
    return BSTScatterTableKernel_deadbeef_CachedShape;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CachedShape

// @f4 0x140270430  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ShapeRef {
extern char BSTScatterTableKernel_deadbeef_ShapeRef;

char *BSTScatterTableKernel_QTerminatorAddr_ShapeRef() { return &BSTScatterTableKernel_deadbeef_ShapeRef; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ShapeRef

// @f4 0x140270440  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_hknpBodyId_uint;

// Returns the address of the global slot BSTScatterTableKernel_deadbeef_hknpBodyId_uint.
void** BSTScatterTableKernel_QTerminatorAddr_hknpBodyId_uint()
{
    return &BSTScatterTableKernel_deadbeef_hknpBodyId_uint;
}

// @f4 0x140270450  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Reallocate {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Reallocate()
{
    NVFlex_PinnedArrayAllocator_Reallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_Reallocate

// @f4 0x140270460  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NVFlex_DebrisRenderer_Release {
// NiPointer_NVFlex_DebrisRenderer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class DebrisRenderer {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NVFlex_DebrisRenderer_Release(DebrisRenderer* a_object);
};

void Object::NiPointer_NVFlex_DebrisRenderer_Release(DebrisRenderer* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NVFlex_DebrisRenderer_Release

// @f4 0x140270480  bscore/BSTArray.inl:1040
void BSTArray_NVFlex_Simulation_Explosion_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}

// @f4 0x140270660  bscore/BSTArray.inl:380
namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 4  /* sizeof(int) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetSize

// @f4 0x1402706f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_SetSize {
namespace NVFlex
{
    // The block allocator of the Flex simulation's arrays.  src: PC_PDB_2019 (class layout)
    class PinnedArrayAllocator
    {
    public:
        // src: PC_PDB_2019 0x14026ad40
        bool Allocate(uint32_t auiMinNewSize, uint32_t auiElemSize);
        // src: PC_PDB_2019 0x14026ad90
        bool Reallocate(uint32_t aMinNewSizeInItems, uint32_t aFrontCopyCount, uint32_t aShiftCount, uint32_t aBackCopyCount,
                        uint32_t aElemSize);

        void* pBuffer;
        uint32_t uiAllocSize;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->pBuffer);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->uiAllocSize) {
        if (this->uiAllocSize == 0) {
            result = this->Allocate(aiNewSize, sizeof(T));
        } else {
            result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1402706f0
template bool BSTArray<float, NVFlex::PinnedArrayAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_float_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x1402708c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct LocalQuaternion
{
    LocalQuaternion() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct LocalPinnedArrayAllocator
{
    // Allocate
    bool BSTArrayHeapAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool BSTArrayHeapAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray : public LocalPinnedArrayAllocator
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(LocalQuaternion* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) LocalQuaternion;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray::BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = BSTArrayHeapAllocator_Allocate(aiNewSize, sizeof(LocalQuaternion));
                }
                else
                {
                    bResult = BSTArrayHeapAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(LocalQuaternion));
                }
                if (bResult)
                {
                    ConstructItems((LocalQuaternion*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((LocalQuaternion*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize

// @f4 0x1402709b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize

// @f4 0x140270a40  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_SetSize {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool NVFlex_PinnedArrayAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool NVFlex_PinnedArrayAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = NVFlex_PinnedArrayAllocator_Allocate(this, aiNewSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = NVFlex_PinnedArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint3_NVFlex_PinnedArrayAllocator_SetSize

// @f4 0x140270ad0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_SetSize {
struct NiPoint4;  // NiPoint4
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint4Array::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(NiPoint4) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(NiPoint4) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint4_BSTArrayHeapAllocator_SetSize

// @f4 0x140270cb0  Havok/physics/physics/dynamics/world/hknpWorld.inl:128

struct hknpBody
{
	uint8_t unk00[0x40];
	uint32_t m_flags;
	uint8_t unk44[0x90 - 0x44];
	bool isAddedToWorld() const { return (m_flags & 3) != 0; }
};

class hknpBodyManager
{
public:
	class BodyIterator
	{
	public:
		BodyIterator(const hknpBodyManager& manager) : m_bodyManager(manager), m_bodyIndex(0) { next(); }
		void next()
		{
			const int peak = m_bodyManager.m_peakBodyIndex;
			for (m_bodyIndex++; m_bodyIndex <= peak; m_bodyIndex++)
			{
				if (m_bodyManager.m_bodies[m_bodyIndex].isAddedToWorld())
					return;
			}
			m_bodyIndex = -1;
		}
		const hknpBodyManager& m_bodyManager;
		int m_bodyIndex;
	};

	uint8_t unk00[0x10];
	hknpBody* m_bodies;
	uint8_t unk18[0x60 - 0x18];
	int m_peakBodyIndex;
};

struct ReadAccessGuard
{
	ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
	~ReadAccessGuard() { check.releaseReadAccess(); }
	hknpThreadSafetyCheck& check;
};

class hknpWorld
{
public:
	uint8_t unk00[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t unk78[0x690 - 0x78];
	hknpThreadSafetyCheck m_readWriteCheck;
	hknpBodyManager::BodyIterator getBodyIterator() const;
};

// src: PC_PDB_2019 0x140270cb0
hknpBodyManager::BodyIterator hknpWorld::getBodyIterator() const
{
	ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_readWriteCheck));
	return hknpBodyManager::BodyIterator(m_bodyManager);
}

// @f4 0x1429bdd00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation

// @f4 0x1429bdd30  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Simulation(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bdd40  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation);
}

// @f4 0x1429bdd50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation

// @f4 0x1429bdd60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation

// @f4 0x1429bdd70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation

// @f4 0x1429bdd80  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation);
}

// @f4 0x1429bdd90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Simulation {
extern float DEG_1_Simulation;
extern float real_41700000;
extern float DEG_15_Simulation;

void init_DEG_15_Simulation()
{
	DEG_15_Simulation = real_41700000 * DEG_1_Simulation;
}
}   // namespace ns_init_DEG_15_Simulation

// @f4 0x1429bddb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Simulation {
extern float DEG_TO_RAD_Simulation;
extern float DEG_1_Simulation;

void init_DEG_1_Simulation()
{
    DEG_1_Simulation = DEG_TO_RAD_Simulation;
}
}   // namespace ns_init_DEG_1_Simulation

// @f4 0x1429bddd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Simulation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Simulation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Simulation, 0);
}

// @f4 0x1429bdde0  shared/nvflex/defaults.h:22
extern float default_radius_Simulation;
extern float real_3f000000;
extern float default_collisionDistance_Simulation;

void init_NVFlex_default_collisionDistance_Simulation()
{
	default_collisionDistance_Simulation = real_3f000000 * default_radius_Simulation;
}

// @f4 0x1429bde00  shared/nvflex/defaults.h:37
namespace ns_init_NVFlex_default_gravity_Simulation {
extern float fHk2BSScaleSC_Simulation;
extern float real_c11cf5c3;
extern float default_gravity_Simulation;

void init_NVFlex_default_gravity_Simulation()
{
	default_gravity_Simulation = real_c11cf5c3 * fHk2BSScaleSC_Simulation;
}
}   // namespace ns_init_NVFlex_default_gravity_Simulation

// @f4 0x1429bde20  shared/nvflex/defaults.h:28
namespace ns_init_NVFlex_default_maxSpeed_Simulation {
extern float fHk2BSScaleSC_Simulation;
extern float real_42480000;
extern float default_maxSpeed_Simulation;

void init_NVFlex_default_maxSpeed_Simulation()
{
	default_maxSpeed_Simulation = real_42480000 * fHk2BSScaleSC_Simulation;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_Simulation

// @f4 0x1429bde40  shared/nvflex/defaults.h:20
namespace ns_init_NVFlex_default_radius_Simulation {
extern float fHk2BSScaleSC_Simulation;
extern float real_3d4ccccd;
extern float default_radius_Simulation;

void init_NVFlex_default_radius_Simulation()
{
	default_radius_Simulation = real_3d4ccccd * fHk2BSScaleSC_Simulation;
}
}   // namespace ns_init_NVFlex_default_radius_Simulation

// @f4 0x1429bde60  shared/nvflex/defaults.h:32
extern float default_radius_Simulation;
extern float real_3e99999a;
extern float default_sleepThreshold_Simulation;

void init_NVFlex_default_sleepThreshold_Simulation()
{
	default_sleepThreshold_Simulation = real_3e99999a * default_radius_Simulation;
}

// @f4 0x1429bde80  shared/nvflex/defaults.h:33
namespace ns_init_NVFlex_default_solidRestDistance_Simulation {
extern float default_radius_Simulation;
extern float default_solidRestDistance_Simulation;

void init_NVFlex_default_solidRestDistance_Simulation()
{
    default_solidRestDistance_Simulation = default_radius_Simulation;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_Simulation

// @f4 0x1429bdea0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Simulation {
extern float fHk2BSScaleSC_Simulation;
extern float fBS2HkScaleSC_Simulation;

float init_bhkConvert_fBS2HkScaleSC_Simulation()
{
    fBS2HkScaleSC_Simulation = 1.0f / fHk2BSScaleSC_Simulation;
    return 1.0f / fHk2BSScaleSC_Simulation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Simulation

// @f4 0x1429bdec0  shared/nvflex/simulation.cpp:69
namespace ns_init_NVFlex_fKillRadius0 {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INIPrefSettingCollection_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius0;
void SettingDestructor_fKillRadius0_NVFlex();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fKillRadius0:NVFlex"
void InitINIPrefSetting_fKillRadius0_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius0, 2000.0f);
    atexit_atonexit(SettingDestructor_fKillRadius0_NVFlex);
}
}   // namespace ns_init_NVFlex_fKillRadius0

// @f4 0x1429bdf30  shared/nvflex/simulation.cpp:70
namespace ns_init_NVFlex_fKillRadius1 {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INIPrefSettingCollection_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius1;
void SettingDestructor_fKillRadius1_NVFlex();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fKillRadius1:NVFlex"
void InitINIPrefSetting_fKillRadius1_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius1, 3000.0f);
    atexit_atonexit(SettingDestructor_fKillRadius1_NVFlex);
}
}   // namespace ns_init_NVFlex_fKillRadius1

// @f4 0x1429bdfa0  shared/nvflex/simulation.cpp:71
namespace ns_init_NVFlex_fKillRadius2 {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INIPrefSettingCollection_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius2;
void SettingDestructor_fKillRadius2_NVFlex();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fKillRadius2:NVFlex"
void InitINIPrefSetting_fKillRadius2_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius2, 4000.0f);
    atexit_atonexit(SettingDestructor_fKillRadius2_NVFlex);
}
}   // namespace ns_init_NVFlex_fKillRadius2

// @f4 0x1429be010  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Simulation {
extern float DEG_15_Simulation;
extern float fMaxAngleToConsiderForwardC_Simulation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Simulation()
{
    fMaxAngleToConsiderForwardC_Simulation = DEG_15_Simulation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Simulation

// @f4 0x1429be030  bspathfinding/MovementDefines.h:205
extern float DEG_1_Simulation;
extern float fSmallAngleS_Simulation;

void init_Movement_Constants_fSmallAngleS_Simulation()
{
    fSmallAngleS_Simulation = DEG_1_Simulation;
}

// @f4 0x1429be050  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Simulation {
extern float DEG_1_Simulation;
extern float fSmallAngleSpeedS_Simulation;

void init_Movement_Constants_fSmallAngleSpeedS_Simulation()
{
    fSmallAngleSpeedS_Simulation = DEG_1_Simulation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Simulation

// @f4 0x1429be070  shared/nvflex/simulation.cpp:75
namespace ns_init_NVFlex_iMaxNeighbors0 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors0;   // INIPrefSetting "iMaxNeighbors0:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxNeighbors0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors0:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors0)
void InitINIPrefSetting_iMaxNeighbors0_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxNeighbors0);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxNeighbors0);
}
}   // namespace ns_init_NVFlex_iMaxNeighbors0

// @f4 0x1429be0d0  shared/nvflex/simulation.cpp:76
namespace ns_init_NVFlex_iMaxNeighbors1 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors1;   // INIPrefSetting "iMaxNeighbors1:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxNeighbors1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors1:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors1)
void InitINIPrefSetting_iMaxNeighbors1_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxNeighbors1);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxNeighbors1);
}
}   // namespace ns_init_NVFlex_iMaxNeighbors1

// @f4 0x1429be130  shared/nvflex/simulation.cpp:77


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors2;   // INIPrefSetting "iMaxNeighbors2:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxNeighbors2();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors2:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors2)
void InitINIPrefSetting_iMaxNeighbors2_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxNeighbors2);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxNeighbors2);
}

// @f4 0x1429be190  shared/nvflex/simulation.cpp:72
namespace ns_init_NVFlex_iMaxParticles0 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles0;   // INIPrefSetting "iMaxParticles0:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxParticles0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles0:NVFlex" (the key of the setting at NVFlex_iMaxParticles0)
void InitINIPrefSetting_iMaxParticles0_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxParticles0);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxParticles0);
}
}   // namespace ns_init_NVFlex_iMaxParticles0

// @f4 0x1429be1f0  shared/nvflex/simulation.cpp:73
namespace ns_init_NVFlex_iMaxParticles1 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles1;   // INIPrefSetting "iMaxParticles1:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxParticles1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles1:NVFlex" (the key of the setting at NVFlex_iMaxParticles1)
void InitINIPrefSetting_iMaxParticles1_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxParticles1);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxParticles1);
}
}   // namespace ns_init_NVFlex_iMaxParticles1

// @f4 0x1429be250  shared/nvflex/simulation.cpp:74
namespace ns_init_NVFlex_iMaxParticles2 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles2;   // INIPrefSetting "iMaxParticles2:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iMaxParticles2();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles2:NVFlex" (the key of the setting at NVFlex_iMaxParticles2)
void InitINIPrefSetting_iMaxParticles2_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iMaxParticles2);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iMaxParticles2);
}
}   // namespace ns_init_NVFlex_iMaxParticles2

// @f4 0x1429be2b0  shared/nvflex/simulation.cpp:68


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iQuality;   // INIPrefSetting "iQuality:NVFlex"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_NVFlex_iQuality();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iQuality:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iQuality:NVFlex" (the key of the setting at NVFlex_iQuality)
void InitINIPrefSetting_iQuality_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&NVFlex_iQuality);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NVFlex_iQuality);
}

// @f4 0x1429be310  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Simulation {
extern "C" float fBS2HkScaleSC_Simulation;
extern "C" float vBS2HkScaleSC_Simulation;
extern "C" float vBS2HkScaleSC_m128_f32_1_Simulation;
extern "C" float vBS2HkScaleSC_m128_f32_2_Simulation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_Simulation()
{
    float v = fBS2HkScaleSC_Simulation;
    vBS2HkScaleSC_Simulation = v;
    vBS2HkScaleSC_m128_f32_1_Simulation = v;
    vBS2HkScaleSC_m128_f32_2_Simulation = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Simulation

// @f4 0x1429be340  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Simulation {
extern "C" float fHk2BSScaleSC_Simulation;
extern "C" float vHk2BSScaleSC_Simulation;
extern "C" float vHk2BSScaleSC_m128_f32_1_Simulation;
extern "C" float vHk2BSScaleSC_m128_f32_2_Simulation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_Simulation()
{
    float v = fHk2BSScaleSC_Simulation;
    vHk2BSScaleSC_Simulation = v;
    vHk2BSScaleSC_m128_f32_1_Simulation = v;
    vHk2BSScaleSC_m128_f32_2_Simulation = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Simulation

// @f4 0x142b61090
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Simulation

// @f4 0x142b610f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Simulation

// @f4 0x142b61100
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Simulation()
{
}

// @f4 0x142b61110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Simulation

// @f4 0x142b61120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Simulation

// @f4 0x142b61130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Simulation

// @f4 0x142b61140
namespace ns_atexit_NVFlex_fKillRadius0 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fKillRadius0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius0;

void SettingDestructor_fKillRadius0_NVFlex()
{
    NVFlex_fKillRadius0 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_fKillRadius0);

    Setting_dtor(&NVFlex_fKillRadius0);
}
}   // namespace ns_atexit_NVFlex_fKillRadius0

// @f4 0x142b61180
namespace ns_atexit_NVFlex_fKillRadius1 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fKillRadius1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius1;

void SettingDestructor_fKillRadius1_NVFlex()
{
    NVFlex_fKillRadius1 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_fKillRadius1);

    Setting_dtor(&NVFlex_fKillRadius1);
}
}   // namespace ns_atexit_NVFlex_fKillRadius1

// @f4 0x142b611c0
namespace ns_atexit_NVFlex_fKillRadius2 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fKillRadius2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius2;

void SettingDestructor_fKillRadius2_NVFlex()
{
    NVFlex_fKillRadius2 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_fKillRadius2);

    Setting_dtor(&NVFlex_fKillRadius2);
}
}   // namespace ns_atexit_NVFlex_fKillRadius2

// @f4 0x142b61200
namespace ns_atexit_NVFlex_iMaxNeighbors0 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxNeighbors0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxNeighbors0;

void SettingDestructor_iMaxNeighbors0_NVFlex()
{
    NVFlex_iMaxNeighbors0 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iMaxNeighbors0);

    Setting_dtor(&NVFlex_iMaxNeighbors0);
}
}   // namespace ns_atexit_NVFlex_iMaxNeighbors0

// @f4 0x142b61240
namespace ns_atexit_NVFlex_iMaxNeighbors1 {
struct PreferenceSettingStorage
{
    const void* vtable;
};

struct PreferenceCollectionStorage
{
    virtual void Slot0();
    virtual void Add();
    virtual void Register(PreferenceSettingStorage* setting);
};

extern const void* SettingT_INIPrefSettingCollection_vftable[];
extern PreferenceSettingStorage NVFlex_iMaxNeighbors1;
extern PreferenceCollectionStorage* SettingT_INIPrefSettingCollection_pCollection;
extern void SettingT_INIPrefSettingCollection_InitCollection();
extern void Setting_dtor(PreferenceSettingStorage* setting);

// src: reasoned name; registers the static preference setting located in this unit.
void RegisterStaticPreferenceSetting()
{
    NVFlex_iMaxNeighbors1.vtable = SettingT_INIPrefSettingCollection_vftable;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(&NVFlex_iMaxNeighbors1);
    Setting_dtor(&NVFlex_iMaxNeighbors1);
}
}   // namespace ns_atexit_NVFlex_iMaxNeighbors1

// @f4 0x142b61280
namespace ns_atexit_NVFlex_iMaxNeighbors2 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxNeighbors2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxNeighbors2;

void SettingDestructor_iMaxNeighbors2_NVFlex()
{
    NVFlex_iMaxNeighbors2 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iMaxNeighbors2);

    Setting_dtor(&NVFlex_iMaxNeighbors2);
}
}   // namespace ns_atexit_NVFlex_iMaxNeighbors2

// @f4 0x142b612c0
namespace ns_atexit_NVFlex_iMaxParticles0 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxParticles0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles0;

void SettingDestructor_iMaxParticles0_NVFlex()
{
    NVFlex_iMaxParticles0 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iMaxParticles0);

    Setting_dtor(&NVFlex_iMaxParticles0);
}
}   // namespace ns_atexit_NVFlex_iMaxParticles0

// @f4 0x142b61300
namespace ns_atexit_NVFlex_iMaxParticles1 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxParticles1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles1;

void SettingDestructor_iMaxParticles1_NVFlex()
{
    NVFlex_iMaxParticles1 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iMaxParticles1);

    Setting_dtor(&NVFlex_iMaxParticles1);
}
}   // namespace ns_atexit_NVFlex_iMaxParticles1

// @f4 0x142b61340
namespace ns_atexit_NVFlex_iMaxParticles2 {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxParticles2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles2;

void SettingDestructor_iMaxParticles2_NVFlex()
{
    NVFlex_iMaxParticles2 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iMaxParticles2);

    Setting_dtor(&NVFlex_iMaxParticles2);
}
}   // namespace ns_atexit_NVFlex_iMaxParticles2

// @f4 0x142b61380
namespace ns_atexit_NVFlex_iQuality {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iQuality:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iQuality;

void SettingDestructor_iQuality_NVFlex()
{
    NVFlex_iQuality = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&NVFlex_iQuality);

    Setting_dtor(&NVFlex_iQuality);
}
}   // namespace ns_atexit_NVFlex_iQuality
