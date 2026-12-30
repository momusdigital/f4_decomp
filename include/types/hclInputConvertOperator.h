// hclInputConvertOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"

class hclBuffer;
class hclClothInstance;
class hkBool;

class hclInputConvertOperator : public hclOperator
{
public:
    virtual ~hclInputConvertOperator();
    virtual hkBool spuSupported(const hclClothInstance *) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;

    unsigned int m_userBufferIndex;   // 0x20
    unsigned int m_shadowBufferIndex;   // 0x24
    __declspec(align(8)) uint8_t m_conversionInfo[0x2a];   // hclRuntimeConversionInfo, 0x28
};   // 0x58
