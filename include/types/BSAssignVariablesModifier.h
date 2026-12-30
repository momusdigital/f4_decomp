// BSAssignVariablesModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbNode;

class BSAssignVariablesModifier : public hkbModifier
{
public:
    virtual ~BSAssignVariablesModifier();
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);

    float m_floatVariable1;   // 0x58
    float m_floatValue1;   // 0x5c
    float m_floatVariable2;   // 0x60
    float m_floatValue2;   // 0x64
    float m_floatVariable3;   // 0x68
    float m_floatValue3;   // 0x6c
    float m_floatVariable4;   // 0x70
    float m_floatValue4;   // 0x74
    float m_floatVariable5;   // 0x78
    float m_floatValue5;   // 0x7c
    float m_floatVariable6;   // 0x80
    float m_floatValue6;   // 0x84
    float m_floatVariable7;   // 0x88
    float m_floatValue7;   // 0x8c
    float m_floatVariable8;   // 0x90
    float m_floatValue8;   // 0x94
    float m_floatVariable9;   // 0x98
    float m_floatValue9;   // 0x9c
    float m_floatVariable10;   // 0xa0
    float m_floatValue10;   // 0xa4
    float m_floatVariable11;   // 0xa8
    float m_floatValue11;   // 0xac
    float m_floatVariable12;   // 0xb0
    float m_floatValue12;   // 0xb4
    float m_floatVariable13;   // 0xb8
    float m_floatValue13;   // 0xbc
    float m_floatVariable14;   // 0xc0
    float m_floatValue14;   // 0xc4
    float m_floatVariable15;   // 0xc8
    float m_floatValue15;   // 0xcc
    float m_floatVariable16;   // 0xd0
    float m_floatValue16;   // 0xd4
    float m_floatVariable17;   // 0xd8
    float m_floatValue17;   // 0xdc
    float m_floatVariable18;   // 0xe0
    float m_floatValue18;   // 0xe4
    float m_floatVariable19;   // 0xe8
    float m_floatValue19;   // 0xec
    float m_floatVariable20;   // 0xf0
    float m_floatValue20;   // 0xf4
    int m_intVariable1;   // 0xf8
    int m_intValue1;   // 0xfc
    int m_intVariable2;   // 0x100
    int m_intValue2;   // 0x104
    int m_intVariable3;   // 0x108
    int m_intValue3;   // 0x10c
    int m_intVariable4;   // 0x110
    int m_intValue4;   // 0x114
};   // 0x118
