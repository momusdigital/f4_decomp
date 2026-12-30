// NiParticles: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSGeometry.h"

class NiCloningProcess;
class NiObject;
class NiParticlesData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiParticles : public BSGeometry
{
public:
    virtual ~NiParticles();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiParticles *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    static NiObject *CreateObject();
    static void RecordParticleUpdate(unsigned int);
    float ComputeParticleDistanceFadeSettings(const NiPoint3 &, const NiPoint3 &) const;

    NiPointer<NiParticlesData> m_spModelData;   // 0x160
    unsigned short sFarFadeBegin;   // 0x168
    unsigned short sFarFadeEnd;   // 0x16a
    unsigned short sNearFadeBegin;   // 0x16c
    unsigned short sNearFadeEnd;   // 0x16e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetActiveVertexCount() const;
    unsigned int GetSubTextureOffsetCount();
    NiParticlesData *QModelData();
    bool ShouldSort();
};   // 0x170
