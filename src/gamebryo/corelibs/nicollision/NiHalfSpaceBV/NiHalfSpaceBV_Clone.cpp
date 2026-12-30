#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiStream.h"

// src: PC_PDB_2019 0x141bee740 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


// src: PDB 1.10.155 (members, the default constructor)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};


// src: PDB 1.10.155 (base, members, the copy constructor and its parameter, GetPlane, GetCenter, SetPlane, the
// overrides)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiHalfSpaceBV& kABV) : NiBoundingVolume()
    {
        SetPlane(kABV.GetPlane());
        m_kCenter = kABV.GetCenter();
    }

    const NiPlane& GetPlane() const { return m_kPlane; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    void SetPlane(const NiPlane& kPlane);

    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&);
    virtual NiBoundingVolume* Create() const;
    virtual NiBoundingVolume* Clone() const;
    virtual void Copy(const NiBoundingVolume&);
    virtual bool operator==(const NiBoundingVolume&) const;

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// A copy of this half space.
NiBoundingVolume* NiHalfSpaceBV::Clone() const
{
    NiHalfSpaceBV* clone = new NiHalfSpaceBV(*this);
    return clone;
}