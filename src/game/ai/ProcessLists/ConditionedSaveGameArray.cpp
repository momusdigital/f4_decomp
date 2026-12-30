#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/BGSSaveGameBuffer.h"

class BSTempEffect;

enum TEMP_EFFECT_TYPE;



// A short-lived visual effect attached to a reference
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void unk18();
    virtual void unk20();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual bool RegisterStreamables(void* apStream);
    virtual void SaveBinary(void* apStream);
    virtual bool IsEqual(const BSTempEffect* apOther);
    virtual void ProcessClone(void* apCloningProcess);
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual const void* GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update(bool abCallback, float afTimeElapsed) {}
    virtual void Get3D();
    virtual bool GetShouldSave();
    virtual void GetClearWhenCellIsUnloaded();
    virtual TEMP_EFFECT_TYPE GetType();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void FinishLoadGame(void* apBuffer);
};

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;

template <>
class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class const_iterator
    {
    public:
        const_iterator(NiPointer<BSTempEffect>* a_p) : m_p(a_p) {}
        NiPointer<BSTempEffect>& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }

    private:
        NiPointer<BSTempEffect>* m_p;
    };

    bool empty() const { return size == 0; }
    const_iterator begin() { return const_iterator(empty() ? nullptr : static_cast<NiPointer<BSTempEffect>*>(data)); }
    const_iterator end() { return const_iterator(empty() ? nullptr : static_cast<NiPointer<BSTempEffect>*>(data) + size); }
};

namespace {

// Saves the effects that are worth saving, headed by their number
// src: PC_PDB_2019 0x140f13e00
void ConditionedSaveGameArray(BGSSaveGameBuffer* apSaveGameBuffer, TempEffectArray& arArray)
{
    BGSSaveGameBuffer* pBuffer = apSaveGameBuffer;
    unsigned int uiCount = 0;
    for (NiPointer<BSTempEffect>& spEffect : arArray) {
        if (spEffect->GetShouldSave())
            ++uiCount;
    }

    pBuffer->SaveVariableSizedValue(uiCount);

    for (NiPointer<BSTempEffect>& spEffect : arArray) {
        if (spEffect->GetShouldSave()) {
            const TEMP_EFFECT_TYPE eType = spEffect->GetType();
            pBuffer->SaveDataEndian(&eType, sizeof(eType), 4, 0);
            spEffect->SaveGame(pBuffer);
        }
    }
}
}
