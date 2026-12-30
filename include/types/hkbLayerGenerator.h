// hkbLayerGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkReferencedObject;
class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGenerator;
class hkbGeneratorOutput;

class hkbLayerGenerator : public hkbGenerator
{
public:
    virtual ~hkbLayerGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    void setGenerator(int, hkbGenerator *);
    void setBoneWeight(int, int, float);
    float getBoneWeight(int, int) const;
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    __declspec(align(8)) uint8_t m_layers[0x10];   // hkArray<hkbLayer *,hkContainerHeapAllocator>, 0x88
    short m_indexOfSyncMasterChild;   // 0x98
    uint8_t m_flags[0x2];   // hkFlags<enum hkbLayerGenerator::LayerFlagBits,unsigned short>, 0x9a
    int m_numActiveLayers;   // 0x9c
    __declspec(align(8)) uint8_t m_layerInternalStates[0x10];   // hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>, 0xa0
    hkBool m_initSync;   // 0xb0
};   // 0xb8
