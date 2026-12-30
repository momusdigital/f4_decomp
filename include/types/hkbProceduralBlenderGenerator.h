// hkbProceduralBlenderGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkStringPtr;
class hkbBlenderGenerator;
class hkbCharacter;
class hkbContext;
class hkbGenerator;

class hkbProceduralBlenderGenerator : public hkbGenerator
{
public:
    virtual ~hkbProceduralBlenderGenerator();
    virtual int getNumGenerators() const;
    virtual hkbGenerator *getGenerator(int) const;
    virtual void computeBlendWeights(float *) const;
    virtual void cleanup();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    hkbBlenderGenerator *getBlender() const;
    void setBlender(hkbBlenderGenerator *);
    void createBlender(const hkbContext &);
    void destroyBlender();
    void updateWeights(const hkbContext &);

    __declspec(align(8)) uint8_t m_blender[0x8];   // hkRefPtr<hkbBlenderGenerator>, 0x88
};   // 0x90
