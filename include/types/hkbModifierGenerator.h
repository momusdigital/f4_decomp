// hkbModifierGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbModifier;

class hkbModifierGenerator : public hkbGenerator
{
public:
    virtual ~hkbModifierGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    void setModifier(hkbModifier *);
    void setGenerator(hkbGenerator *);

    __declspec(align(8)) uint8_t m_modifier[0x8];   // hkRefPtr<hkbModifier>, 0x88
    __declspec(align(8)) uint8_t m_generator[0x8];   // hkRefPtr<hkbGenerator>, 0x90
};   // 0x98
