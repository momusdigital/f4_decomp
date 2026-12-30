// hkbScriptGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbGenerator.h"

class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;

class hkbScriptGenerator : public hkbGenerator
{
public:
    virtual ~hkbScriptGenerator();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void preUpdate(const hkbContext &, float);

    __declspec(align(8)) uint8_t m_child[0x8];   // hkRefPtr<hkbGenerator>, 0x88
    hkStringPtr m_onActivateScript;   // 0x90
    hkStringPtr m_onPreUpdateScript;   // 0x98
    hkStringPtr m_onGenerateScript;   // 0xa0
    hkStringPtr m_onHandleEventScript;   // 0xa8
    hkStringPtr m_onDeactivateScript;   // 0xb0
    int m_refOnActivate;   // 0xb8
    int m_refOnPreUpdate;   // 0xbc
    int m_refOnGenerate;   // 0xc0
    int m_refOnHandleEvent;   // 0xc4
    int m_refOnDeactivate;   // 0xc8
    float m_timeStep;   // 0xcc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float hasGenerateScript();
};   // 0xd0
