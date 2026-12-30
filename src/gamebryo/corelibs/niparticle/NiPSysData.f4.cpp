// Functions of gamebryo/corelibs/niparticle/NiPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "shared/NiColorA.h"
#include "MemoryManager.h"
#include "shared/NiQuaternion.h"
#include "shared/NiBinaryStream.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"

// @f4 0x141c638b0  gamebryo/corelibs/niparticle/NiPSysData.cpp:136
namespace ns_NiPSysData_CopyMembers {
// src: PC_PDB_2019 0x141c638b0

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    void Deallocate(void* data, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


void* NiMalloc(size_t bytes);
void NiFree(void* data);

class NiMemObject
{
public:
    static void* operator new[](size_t bytes) { return MemoryManager::GetSingleton()->Allocate(bytes, 0, false); }
    static void operator delete[](void* data) { MemoryManager::GetSingleton()->Deallocate(data, false); }
};

class NiPoint3 : public NiMemObject
{
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    float x, y, z;
};

class NiQuaternion : public NiMemObject
{
public:
    NiQuaternion() {}
    float w, x, y, z;
};


struct NiBound
{
    NiPoint3 center;
    union { float radius; int radiusBits; };
    void Set(const NiPoint3& position, float extent)
    {
        center = position;
        radius = extent;
    }
};

class NiParticleInfo : public NiMemObject
{
public:
    NiParticleInfo();
private:
    unsigned char particleState[32];
};
class NiObject
{
public:
    void CopyMembers(NiObject*, NiCloningProcess&);
private:
    unsigned char baseState[16];
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

class NiParticlesData : public NiObject
{
public:
    void ReplaceRotations(NiQuaternion*);
    void ReplaceSizes(float* values); // ReplaceSizes for the array at 0x50
    void ReplaceRadii(float* values); // ReplaceSizes for the array at 0x48
    void ReplaceRotationAngles(float*);
    void ReplaceRotationAxes(NiPoint3*);
    void ReplaceTextureIndices(unsigned char*);
    void ReplaceSubTextureOffsets(NiColorA*, unsigned int);

protected:
    unsigned short initialCount, vertexCount, activeCount;
    unsigned char beforeBound[10];
    NiBound bound;
    NiQuaternion* rotations;
    NiPoint3* vertices;
    NiColorA* colors;
    float* sizes;
    float* radii;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiColorA* subTextureOffsets;
    unsigned char* textureIndices;
    unsigned int subTextureCount;
    float textureAspectRatio;
    float aspectParameters[3];
    NiTFlags<unsigned short, NiParticlesData> flags;
};

class __declspec(align(16)) NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);
private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

static_assert(sizeof(NiPSysData) == 176, "NiPSysData size");

void NiPSysData::CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->vertexCount = vertexCount;
    pkDest->activeCount = activeCount;
    pkDest->vertices = static_cast<NiPoint3*>(NiMalloc(vertexCount * sizeof(NiPoint3)));
    memset(pkDest->vertices, 0, vertexCount * sizeof(NiPoint3));
    if (colors)
        pkDest->colors = static_cast<NiColorA*>(NiMalloc(vertexCount * sizeof(NiColorA)));

    NiQuaternion* newRotations = 0;
    if (rotations)
    {
        newRotations = new NiQuaternion[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiQuaternion);
        memcpy_s(newRotations, bytes, rotations, bytes);
    }
    pkDest->ReplaceRotations(newRotations);

    float* newRadii = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    unsigned int floatBytes = vertexCount * sizeof(float);
    memcpy_s(newRadii, floatBytes, radii, floatBytes);
    pkDest->ReplaceSizes(newRadii);

    float* newSizes = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
    memcpy_s(newSizes, floatBytes, sizes, floatBytes);
    pkDest->ReplaceRadii(newSizes);
    pkDest->activeCount = activeCount;

    if (rotationAngles)
    {
        float* angles = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        memcpy_s(angles, floatBytes, rotationAngles, floatBytes);
        pkDest->ReplaceRotationAngles(angles);
    }
    if (rotationAxes)
    {
        NiPoint3* axes = new NiPoint3[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiPoint3);
        memcpy_s(axes, bytes, rotationAxes, bytes);
        pkDest->ReplaceRotationAxes(axes);
    }
    if (textureIndices)
    {
        unsigned char* indices = static_cast<unsigned char*>(NiMalloc(vertexCount));
        unsigned int bytes = vertexCount;
        memcpy_s(indices, bytes, textureIndices, bytes);
        pkDest->ReplaceTextureIndices(indices);
    }
    if (subTextureOffsets)
    {
        NiColorA* offsets = static_cast<NiColorA*>(NiMalloc(subTextureCount * sizeof(NiColorA)));
        unsigned int bytes = subTextureCount * sizeof(NiColorA);
        memcpy_s(offsets, bytes, subTextureOffsets, bytes);
        pkDest->ReplaceSubTextureOffsets(offsets, subTextureCount);
    }
    pkDest->textureAspectRatio = textureAspectRatio;
    pkDest->flags.Set(0, flags.Get(0));
    pkDest->flags.Set(1, flags.Get(1));
    pkDest->flags.Set(8, flags.Get(8));
    pkDest->aspectParameters[0] = aspectParameters[0];
    pkDest->aspectParameters[1] = aspectParameters[1];
    pkDest->aspectParameters[2] = aspectParameters[2];

    NiParticleInfo* info = 0;
    if (m_pkParticleInfo)
    {
        info = new NiParticleInfo[vertexCount];
        unsigned int bytes = vertexCount * sizeof(NiParticleInfo);
        memcpy_s(info, bytes, m_pkParticleInfo, bytes);
    }
    delete[] pkDest->m_pkParticleInfo;
    pkDest->m_pkParticleInfo = info;

    float* speeds = 0;
    if (m_pfRotationSpeeds)
    {
        speeds = static_cast<float*>(NiMalloc(vertexCount * sizeof(float)));
        unsigned int bytes = vertexCount * sizeof(float);
        memcpy_s(speeds, bytes, m_pfRotationSpeeds, bytes);
    }
    NiFree(pkDest->m_pfRotationSpeeds);
    pkDest->m_pfRotationSpeeds = speeds;
    pkDest->m_usNumAddedParticles = m_usNumAddedParticles;
    pkDest->m_usAddedParticlesBase = m_usAddedParticlesBase;
    pkDest->bound.Set(bound.center, bound.radius);
}
}   // namespace ns_NiPSysData_CopyMembers

// @f4 0x141c63d40  gamebryo/corelibs/niparticle/NiPSysData.cpp:269
namespace ns_NiPSysData_LoadBinary {
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void *NiMalloc_uint64(size_t stSizeInBytes);
class NiMemObject {
public:
    static void *operator new[](size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};
class NiPoint3 : public NiMemObject {
public:
    float x, y, z;
};
class NiParticleInfo : public NiMemObject {
public:
    NiPoint3 velocity;
    float fAge, fLifeSpan, fLastUpdate;
    unsigned short usCode;
    unsigned char flags[6];
    NiParticleInfo();
};
extern void NiQuaternion_ToAngleAxis(const NiQuaternion *self, float &angle, NiPoint3 &axis);
class NiParticlesData {
public:
    virtual void LoadBinary(NiStream&);
    char objectData[0xa];
    unsigned short m_usVertices;
    char boundData[0x1c];
    NiQuaternion *m_pkRotations;
    void *pPositions, *pColors;
    float *m_pfRadii, *m_pfSizes, *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    char textureData[0x28];
};
extern void NiParticlesData_LoadBinary(NiParticlesData *self, NiStream &kStream);
extern void NiParticlesData_ReplaceRotations(NiParticlesData *self, NiQuaternion *pkRotations);
class NiPSysData : public NiParticlesData {
public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
    virtual void LoadBinary(NiStream &kStream);
};

// src: PC_PDB_2019 0x141c63d40
void NiPSysData::LoadBinary(NiStream &kStream)
{
    NiParticlesData_LoadBinary(this, kStream);
    if (kStream.m_uiNifFileVersion < 0x0a030005 && m_pkRotations) {
        m_pfRotationAngles = static_cast<float*>(NiMalloc_uint64(m_usVertices * sizeof(float)));
        m_pkRotationAxes = new NiPoint3[m_usVertices];
        for (unsigned short i = 0; i < m_usVertices; ++i)
            NiQuaternion_ToAngleAxis(&m_pkRotations[i], m_pfRotationAngles[i], m_pkRotationAxes[i]);
        NiParticlesData_ReplaceRotations(this, 0);
    }
    m_pkParticleInfo = new NiParticleInfo[m_usVertices];
    if (kStream.m_uiNifFileVersion >= 0x14000002) {
        bool bHasRotationSpeeds;
        kStream.m_pkIstr->Read(&bHasRotationSpeeds, sizeof(bHasRotationSpeeds));
        if (bHasRotationSpeeds)
            m_pfRotationSpeeds = static_cast<float*>(NiMalloc_uint64(m_usVertices * sizeof(float)));
    } else if (m_pfRotationAngles) {
        m_pfRotationSpeeds = static_cast<float*>(NiMalloc_uint64(m_usVertices * sizeof(float)));
        memset(m_pfRotationSpeeds, 0, m_usVertices * sizeof(float));
    }
}
}   // namespace ns_NiPSysData_LoadBinary

// @f4 0x141c64180  gamebryo/corelibs/niparticle/NiPSysData.cpp:28
namespace ns_NiPSysData_ctor_ushort {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

void* NiMalloc(size_t size);

class NiParticleInfo {
public:
    NiParticleInfo();
    static void* operator new[](size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    unsigned short m_usIndex;
    unsigned short m_usFlags;
};

class NiParticlesData {
public:
    NiParticlesData(unsigned short maxParticles);
    virtual ~NiParticlesData();

private:
    unsigned char m_particleCounts[0xc];

protected:
    unsigned short m_usActive;

private:
    unsigned char m_particleArrays[0x42];

protected:
    float* m_pfRotationAngles;

private:
    unsigned char m_particleState[0x30];
};

class NiPSysData : public NiParticlesData {
public:
    NiPSysData(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations);

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

static_assert(sizeof(NiParticleInfo) == 0x20, "particle info layout");
static_assert(sizeof(NiParticlesData) == 0x90, "particle data base layout");
static_assert(sizeof(NiPSysData) == 0xa8, "particle data layout");

// src: PC_PDB_2019 0x141c64180
NiPSysData::NiPSysData(unsigned short usMaxNumParticles, bool, bool bHasRotations)
    : NiParticlesData(usMaxNumParticles), m_pkParticleInfo(nullptr), m_pfRotationSpeeds(nullptr),
      m_usNumAddedParticles(0), m_usAddedParticlesBase(0) {
    if (bHasRotations) {
        m_pfRotationAngles = static_cast<float*>(NiMalloc(usMaxNumParticles * sizeof(float)));
        memset(m_pfRotationAngles, 0, usMaxNumParticles * sizeof(float));
        m_pfRotationSpeeds = static_cast<float*>(NiMalloc(usMaxNumParticles * sizeof(float)));
        memset(m_pfRotationSpeeds, 0, usMaxNumParticles * sizeof(float));
    }
    m_pkParticleInfo = new NiParticleInfo[usMaxNumParticles];
    m_usActive = 0;
}
}   // namespace ns_NiPSysData_ctor_ushort
