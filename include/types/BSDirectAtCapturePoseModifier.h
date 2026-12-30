// BSDirectAtCapturePoseModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class hkClass;
class BSDirectAtCapturePoseModifier : public hkbModifier
{
public:
    virtual ~BSDirectAtCapturePoseModifier();
    virtual void activate(const hkbContext &);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    int m_capturePoseEventId;   // 0x58
    hkBool m_capturePoseOnActivate;   // 0x5c
    hkBool m_capturePose;   // 0x5d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x60
