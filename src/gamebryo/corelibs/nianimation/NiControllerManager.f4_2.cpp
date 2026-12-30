// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include "shared/NiTObjectArray.h"
#include "types/BSAnimNoteListener.h"

// @f4 0x141c0c3c0  gamebryo/corelibs/nianimation/NiControllerManager.cpp:956
class NiAVObject;
class NiCloningProcess;
class NiStream;
struct NiRTTI;

// src: PC_PDB_2019 and RTTI. Unidentified virtuals preserve the streaming slots.
class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: RTTI.
class NiControllerSequence : public NiObject {};
class NiAVObjectPalette : public NiObject {};

// src: PC_PDB_2019. The assignment retains the new object before releasing the old one.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject)
        {
            if (pkObject)
                pkObject->IncRefCount();
            m_pObject = pkObject;
            if (pkOld)
                pkOld->DecRefCount();
        }
        return *this;
    }
};

// src: PC_PDB_2019 type names. Members describe the stored elements and bounds.
template <class T>
struct NiTSet
{
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T> {};

template <class T>
class NiTObjectSet : public NiTSet<T> {};

extern "C" unsigned int BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject; // src: PC_PDB_2019 deadbeef.

// src: PC_PDB_2019 type name. The entry and table members follow their observed uses.
template <class Key, class Value>
class BSTHashMap
{
    friend class NiControllerManager;
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t unknown00;
    unsigned int unknown08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    uint64_t unknown20;
    Entry* entries;

};

class NiObjectNET;

// src: PC_PDB_2019. The palette maps scene object names to their objects.
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
    friend class NiControllerManager;
    BSTHashMap<BSFixedString, NiAVObject*> m_kHash;
    NiAVObject* m_pkScene;

public:
    ~NiDefaultAVObjectPalette();
    virtual void ResetAndFillFromScenegraph();

    NiDefaultAVObjectPalette() {}
};

// src: PC_PDB_2019 and controller timing fields.
class NiTimeController : public NiObject
{
protected:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;

public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: PC_PDB_2019 0x141c0c3c0
class NiControllerManager : public NiTimeController
{
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;

public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: PC_PDB_2019 0x141c0c3c0
bool NiControllerManager::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    for (unsigned int i = 0; i < m_kSequenceArray.m_usSize; ++i)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.m_pBase[i].m_pObject;
        if (pkSequence)
            pkSequence->RegisterStreamables(kStream);
    }

    if (m_spObjectPalette.m_pObject)
        m_spObjectPalette.m_pObject->RegisterStreamables(kStream);
    else
    {
        void* memory = MemoryManager::Instance().Allocate(sizeof(NiDefaultAVObjectPalette), 0, false);
        NiDefaultAVObjectPalette* pkPalette;
        if (memory)
        {
            NiAVObject* pkScene = reinterpret_cast<NiAVObject*>(m_pkTarget);
            pkPalette = new (memory) NiDefaultAVObjectPalette;
            unsigned int roundedCapacity = 1;
            for (unsigned int remainingShifts = 31; roundedCapacity < 37; roundedCapacity *= 2)
            {
                if (remainingShifts-- == 0)
                    break;
            }

            auto& map = pkPalette->m_kHash;
            map.capacity = roundedCapacity;
            map.freeCount = roundedCapacity;
            typedef BSTHashMap<BSFixedString, NiAVObject*>::Entry PaletteEntry;
            map.sentinel = reinterpret_cast<PaletteEntry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject);
            map.freeOffset = roundedCapacity;

            PaletteEntry* entries = static_cast<PaletteEntry*>(
                MemoryManager::Instance().Allocate(roundedCapacity * sizeof(PaletteEntry), 0, false));
            map.entries = entries;
            if (entries)
            {
                unsigned int remaining = map.capacity;
                if (remaining)
                {
                    do
                    {
                        entries->next = nullptr;
                        ++entries;
                    } while (--remaining);
                }
            }

            pkPalette->m_pkScene = pkScene;
            pkPalette->NiDefaultAVObjectPalette::ResetAndFillFromScenegraph();
        }
        else
        {
            pkPalette = nullptr;
        }
        m_spObjectPalette = pkPalette;
    }

    return true;
}
