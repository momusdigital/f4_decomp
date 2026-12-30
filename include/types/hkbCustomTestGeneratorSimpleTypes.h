// hkbCustomTestGeneratorSimpleTypes: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"
#include "types/hkbCustomTestGeneratorHiddenTypes.h"

struct hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes
{
public:
    virtual ~hkbCustomTestGeneratorSimpleTypes();

    __int64 m_simpleTypeHkInt64;   // 0x98
    unsigned __int64 m_simpleTypeHkUint64;   // 0xa0
    bool m_simpleHiddenTypeCopyStart;   // 0xa8
    bool m_simpleTypeBool;   // 0xa9
    hkBool m_simpleTypeHkBool;   // 0xaa
    const char *m_simpleTypeCString;   // 0xb0
    hkStringPtr m_simpleTypeHkStringPtr;   // 0xb8
    signed char m_simpleTypeHkInt8;   // 0xc0
    short m_simpleTypeHkInt16;   // 0xc2
    int m_simpleTypeHkInt32;   // 0xc4
    unsigned char m_simpleTypeHkUint8;   // 0xc8
    unsigned short m_simpleTypeHkUint16;   // 0xca
    unsigned int m_simpleTypeHkUint32;   // 0xcc
    float m_simpleTypeHkReal;   // 0xd0
    signed char m_simpleTypeHkInt8Default;   // 0xd4
    short m_simpleTypeHkInt16Default;   // 0xd6
    int m_simpleTypeHkInt32Default;   // 0xd8
    unsigned char m_simpleTypeHkUint8Default;   // 0xdc
    unsigned short m_simpleTypeHkUint16Default;   // 0xde
    unsigned int m_simpleTypeHkUint32Default;   // 0xe0
    float m_simpleTypeHkRealDefault;   // 0xe4
    signed char m_simpleTypeHkInt8Clamp;   // 0xe8
    short m_simpleTypeHkInt16Clamp;   // 0xea
    int m_simpleTypeHkInt32Clamp;   // 0xec
    unsigned char m_simpleTypeHkUint8Clamp;   // 0xf0
    unsigned short m_simpleTypeHkUint16Clamp;   // 0xf2
    unsigned int m_simpleTypeHkUint32Clamp;   // 0xf4
    float m_simpleTypeHkRealClamp;   // 0xf8
    bool m_simpleHiddenTypeCopyEnd;   // 0xfc
};   // 0x100
