// NiParticleSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiParticles.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPSysModifier;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiParticleSystem : public NiParticles
{
public:
    virtual ~NiParticleSystem();
    virtual void UpdateSystem(float);
    virtual void Do_UpdateSystem(float);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiParticleSystem *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    static NiObject *CreateObject();
    void AddModifier(NiPSysModifier *);
    NiPSysModifier *GetModifierByName(const BSFixedString &);
    unsigned int GetModifierCount() const;
    NiPSysModifier *GetModifierAt(unsigned int);
    void InitializeNewParticle(unsigned short, NiPoint3 *);
    float GetLastTime() const;
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void ProcessClone(NiCloningProcess &);
    static void FindMinBeginKeyTimeRecursive(NiAVObject *, float &);
    void PerformSystemReset();
    void UpdateSystemTransform(NiUpdateData &);

    __declspec(align(8)) uint8_t m_kModifierList[0x18];   // NiTPointerList<NiPointer<NiPSysModifier> >, 0x170
    float fLODEmitScale;   // 0x188
    float fLODLastEmitScale;   // 0x18c
    float fLODSizeScale;   // 0x190
    float fEmitScale;   // 0x194
    float m_fLastTime;   // 0x198
    bool m_bResetSystem;   // 0x19c
    bool m_bDynamicBounds;   // 0x19d
    bool m_bWorldSpace;   // 0x19e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetWorldSpace() const;
    void SetDynamicBounds(bool);
    void SetLODEmitScale(float);
    void SetLODSizeScale(float);
    float QLODEmitScale() const;
    float QLODLastEmitScale() const;
    float QLODSizeScale() const;
    float QEmitScale() const;
};   // 0x1a0
