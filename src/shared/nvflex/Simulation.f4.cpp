// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"
#include "types/FlexParams.h"

// @f4 0x14026bb10  shared/nvflex/simulation.cpp:183
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_NVFlex_Simulation_addRigid {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS



class PlayerCharacter {
public:
    const NiPoint3& GetLastKnownGoodPosition() const {
        return LastKnownGoodPosition;
    }

protected:
    unsigned char pad_0000[0x700];
    NiPoint3A LastKnownGoodPosition;
};

extern NiPointer<PlayerCharacter> pPlayer;

class NiQuaternion {
public:
    NiQuaternion(float fW, float fX, float fY, float fZ);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

namespace BSRandom {
    float FloatNeg1To1();
}

struct FlexExtAsset {
    float* mParticles;
    int mNumParticles;
};


template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffffu) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            new (pSlot) T(arItem);
        }
        return uiIndex;
    }
};

namespace NVFlex {

struct Quaternion {
    Quaternion() {}
    Quaternion(const Quaternion& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z), w(arOther.w) {}
    Quaternion(float fX, float fY, float fZ, float fW)
        : x(fX), y(fY), z(fZ), w(fW) {}

    float x;
    float y;
    float z;
    float w;
};

struct DebrisTemplate {
    char* path;
    FlexExtAsset* asset;
    float scale;
    float frequency;
    float normalVelocity;
    float randomVelocity;
    float lifetime;
};

class DebrisRenderer : public NiRefObject {
public:
    NiPointer<NiAVObject> AddDebris(
        TESObjectCELL* apCell,
        const NiPoint3& arPosition,
        const NiQuaternion& arRotation,
        const DebrisTemplate& arTemplate);
};

Quaternion RandomQRotation();
NiPoint3 Rotate(const Quaternion& arQuat, const NiPoint3& arVec);
void expandPredictedAabb(
    NiPoint3& arLower,
    NiPoint3& arUpper,
    float afRadius,
    const NiPoint3& arPos,
    const NiPoint3& arVel,
    float afDt);

class Simulation {
public:
    struct Instance {
        Quaternion rotation;
        NiPoint3 translation;
        int group;
        int particleOffset;
        int sleepCounter;
        float lifetime;
        NiPointer<NiAVObject> node;
        DebrisTemplate* debris;
    };

    bool addRigid(
        TESObjectCELL* apCell,
        const NiPoint3& arPosition,
        const NiPoint3& arVelocity,
        const NiPoint3&,
        DebrisTemplate* apDebris);

private:
    void* solver;
    void* container;
    FlexParams parameters;
    unsigned char pad_0158[0x3c];
    float maxTimeStep;
    unsigned char pad_0198[0x188];
    BSTArray<Instance, BSTArrayHeapAllocator> instances;
    int groupCounter;
    NiPoint4* positions;
    int* phases;
    NiPoint3* velocities;
    int* activeIndices;
    int numActive;
    float killRadius;
    int maxNeighbors;
    int maxParticles;
    NiPointer<DebrisRenderer> renderer;
    unsigned char pad_0378[0x3c0];
public:
    NiPoint3* simLower;
    NiPoint3* simUpper;
};

// @f4-second-body 0x1402704e0
// src: PC_PDB_2019 0x1402704e0
// NVFlex::Rotate lives in the same object file (Simulation.obj) as addRigid. With its body in the unit the
// compiler knows the return slot does not escape, which is what the game's code for addRigid shows.
NiPoint3 Rotate(const Quaternion& arQuat, const NiPoint3& arVec)
{
    NiPoint3 kAxis(arQuat.x, arQuat.y, arQuat.z);
    return arVec * (2.0f * arQuat.w * arQuat.w - 1.0f)
        + kAxis.Cross(arVec) * arQuat.w * 2.0f
        + kAxis * kAxis.Dot(arVec) * 2.0f;
}


// src: PC_PDB_2019 0x14026bb10
bool Simulation::addRigid(
    TESObjectCELL* cell,
    const NiPoint3& pos,
    const NiPoint3& vel,
    const NiPoint3&,
    DebrisTemplate* apDebris)
{
    NiPoint3 kToPlayer = pos - pPlayer->GetLastKnownGoodPosition();
    if (kToPlayer.Dot(kToPlayer) > killRadius * killRadius) {
        return false;
    }

    if (numActive + apDebris->asset->mNumParticles < maxParticles) {
        Instance inst;
        inst.particleOffset = numActive;
        inst.group = groupCounter++;

        Quaternion randomRot = RandomQRotation();
        NiPoint3 kOmega = NiPoint3(
            BSRandom::FloatNeg1To1(),
            BSRandom::FloatNeg1To1(),
            BSRandom::FloatNeg1To1()) * 100.0f;

        for (int i = 0; i < apDebris->asset->mNumParticles; ++i) {
            float fX = apDebris->asset->mParticles[i * 4 + 0];
            float fY = apDebris->asset->mParticles[i * 4 + 1];
            float fZ = apDebris->asset->mParticles[i * 4 + 2];
            NiPoint3 rotatedPos = Rotate(randomRot, NiPoint3(fX, fY, fZ));
            NiPoint3 worldVel = vel + kOmega.Cross(rotatedPos);
            NiPoint3 worldPos = pos + rotatedPos;

            NiPoint4 kPos;
            kPos.Set(worldPos.x, worldPos.y, worldPos.z, 1.0f);
            positions[numActive + i] = kPos;
            velocities[numActive + i] = worldVel;
            phases[numActive + i] = inst.group;

            expandPredictedAabb(
                *simLower,
                *simUpper,
                parameters.mRadius,
                worldPos,
                worldVel,
                maxTimeStep);
        }

        inst.translation = pos;
        inst.lifetime = apDebris->lifetime;
        inst.rotation = randomRot;
        numActive += apDebris->asset->mNumParticles;
        inst.sleepCounter = 0;
        inst.debris = apDebris;

        NiQuaternion rot(randomRot.w, randomRot.x, randomRot.y, randomRot.z);
        inst.node = renderer->AddDebris(
            cell,
            pos,
            rot,
            *apDebris);

        instances.Add(inst);
        return true;
    }

    return false;
}

}
}   // namespace ns_NVFlex_Simulation_addRigid
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x14026d370  shared/nvflex/simulation.cpp:296
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_NVFlex_Simulation_updateHostSideSolverData {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace NVFlex {
struct Quaternion {
    float x, y, z, w;
};

namespace timer {
class CPU;
}
template <class T> class Timer {
    const char* name;
    double enterTime;
    bool myTimerOff;

public:
    Timer(const char*);
    ~Timer();
};

class PinnedArrayAllocator {
public:
    void* data;
    unsigned capacity;
    bool Allocate(unsigned count, unsigned stride);
    bool Reallocate(unsigned count, unsigned keep, unsigned shift, unsigned tail, unsigned stride);
};

// The solver grows the shared array through its allocator and copies the old prefix.
template <class T, class Allocator> struct SolverArray : BSTArray<T, Allocator> {
    T* items() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    void resize(unsigned count) {
        if (count == 0) {
            if (this->data)
                this->size = 0;
        } else if (count != this->size && count > this->capacity) {
            if (!(this->capacity == 0 ? this->Allocate(count, sizeof(T))
                                      : this->Reallocate(count, this->size, 0, 0, sizeof(T))))
                return;
        }
        this->size = count;
    }
};

struct FlexExtAsset {
    NiPoint4* particles;
    int particleCount;
    unsigned char constraints[0x24];
    int* shapeIndices;
    int shapeIndexCount;
    unsigned char shapeData[0x14];
    NiPoint3* shapeCenters;
};
struct FlexExtInstance {
    void* instanceData;
    FlexExtAsset* asset;
};
typedef BSTArray<Quaternion, PinnedArrayAllocator> RotationArray;
// SetSize receives the pinned rotation array as its object and the new count as its argument.
extern bool BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(RotationArray*, unsigned);

class Simulation {
    struct Instance {
        Quaternion rotation;
        NiPoint3 translation;
        float transformData;
        int particleOffset;
        int hostIndex(unsigned localIndex) const { return particleOffset + localIndex; }
        unsigned char state[0x14];
        FlexExtInstance* instance;
    };

    void updateHostSideSolverData();
public:
    unsigned char solverState[0x198];
    SolverArray<NiPoint4, BSTArrayHeapAllocator> newParticles;
    SolverArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;
    SolverArray<int, BSTArrayHeapAllocator> newPhases;
    SolverArray<int, PinnedArrayAllocator> rigidOffsets;
    SolverArray<int, PinnedArrayAllocator> rigidIndices;
    SolverArray<float, PinnedArrayAllocator> rigidCoefficients;
    SolverArray<NiPoint3, PinnedArrayAllocator> rigidLocalPositions;
    BSTArray<int, PinnedArrayAllocator> rigidDebrisIds;
    RotationArray rigidRotations;
    SolverArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
    unsigned char collisionState[0x98];
    SolverArray<Instance, BSTArrayHeapAllocator> instances;
    int groupCounter;
    NiPoint4* positions;
    int* phases;
    NiPoint3* velocities;
    int* activeIndices;
    int numActive;
};

// src: PC_PDB_2019 0x14026d370
void Simulation::updateHostSideSolverData() {
    Timer<timer::CPU> t("NVFlex::Simulation::updateHostSideSolverData");
    const unsigned rigidCount = instances.size;
    numActive = 0;
    int indexCount = 0;
    for (int64_t i = 0; i < rigidCount; ++i) {
        FlexExtAsset* asset = instances.items()[i].instance->asset;
        numActive += asset->particleCount;
        indexCount += asset->shapeIndexCount;
    }
    newParticles.resize(numActive);
    newVelocities.resize(numActive);
    newPhases.resize(numActive);
    rigidTranslations.resize(rigidCount);
    BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_SetSize(&rigidRotations, rigidCount);
    rigidCoefficients.resize(rigidCount);
    rigidOffsets.resize(rigidCount + 1);
    rigidIndices.resize(indexCount);
    rigidLocalPositions.resize(indexCount);

    // Q14: Bind the instance list and vector outputs before walking the rigid bodies.
    auto& bodies = instances;
    auto& particleOutput = newParticles;
    auto& velocityOutput = newVelocities;
    auto& localPositions = rigidLocalPositions;
    rigidOffsets[0] = 0;
    numActive = 0;
    int shapeIndex = 0;
    int64_t i = 0;
    if (i < rigidCount) {
        unsigned nextShape = 1;
        do {
            Instance& rigid = bodies.items()[i];
            FlexExtAsset* asset = rigid.instance->asset;
            const int particleBase = numActive;
            const int particlesInRigid = asset->particleCount;
            for (int j = 0; j < particlesInRigid; ++j) {
                particleOutput[particleBase + j] = positions[rigid.hostIndex(j)];
                const NiPoint3& velocity = velocities[rigid.hostIndex(j)];
                velocityOutput[particleBase + j] = velocity;
                newPhases[particleBase + j] = phases[rigid.particleOffset + j];
            }
            numActive += particlesInRigid;
            rigidCoefficients.items()[i] = 1.0f;
            rigidTranslations.items()[i] = rigid.translation;
            static_cast<Quaternion*>(rigidRotations.data)[i] = rigid.rotation;
            const int numIndices = asset->shapeIndexCount;
            for (int j = 0; j < numIndices; ++j) {
                const NiPoint3& center = asset->shapeCenters[0];
                const NiPoint4::NiPoint4Struct& p = asset->particles[j].v;
                NiPoint3 relative(p.x - center.x, p.y - center.y, p.z - center.z);
                localPositions[shapeIndex + j] = relative;
                rigidIndices[shapeIndex + j] = particleBase + asset->shapeIndices[j];
            }
            shapeIndex += numIndices;
            rigidOffsets[nextShape++] = shapeIndex;
            rigid.particleOffset = particleBase;
        } while (++i < rigidCount);
    }
    for (int i = 0; i < numActive; ++i)
        activeIndices[i] = i;
    if (numActive) {
        memcpy(positions, newParticles.data, sizeof(NiPoint4) * newParticles.size);
        memcpy(velocities, newVelocities.data, sizeof(NiPoint3) * newVelocities.size);
        memcpy(phases, newPhases.data, sizeof(int) * newPhases.size);
    }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_Simulation_updateHostSideSolverData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
