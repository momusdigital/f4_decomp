#include "hkPlanarPrelude.h"

struct LayerState { float m_weight; float m_timeElapsed; float m_onFraction; int m_fadingState; };
namespace hkTrait { template<> struct IsPodType<LayerState> : public TypeIsPod {}; }
class hkbLayerGeneratorInternalState : public hkReferencedObject {
public:
    int m_numActiveLayers;
    hkArray<LayerState> m_layerInternalStates;
    hkBool m_initSync;
};
class hkbLayerGenerator : public hkReferencedObject {
public:
    char pad[0x9c - sizeof(hkReferencedObject)];
    int m_numActiveLayers;
    hkArray<LayerState> m_layerInternalStates;
    hkBool m_initSync;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

// src: PC_PDB_2019 0x141fcd610
void hkbLayerGenerator::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbLayerGeneratorInternalState& state = static_cast<const hkbLayerGeneratorInternalState&>(internalStateIn);
    m_numActiveLayers = state.m_numActiveLayers;
    m_layerInternalStates = state.m_layerInternalStates;
    m_initSync = state.m_initSync;
}
