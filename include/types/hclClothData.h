// hclClothData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hclAction;
class hclClothState;
class hkClass;
class hclClothData : public hkReferencedObject
{
public:
    virtual ~hclClothData();

    hkStringPtr m_name;   // 0x10
    __declspec(align(8)) uint8_t m_simClothDatas[0x10];   // hkArray<hclSimClothData const *,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_bufferDefinitions[0x10];   // hkArray<hclBufferDefinition const *,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_transformSetDefinitions[0x10];   // hkArray<hclTransformSetDefinition const *,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_operators[0x10];   // hkArray<hclOperator const *,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_clothStateDatas[0x10];   // hkArray<hclClothState const *,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_actions[0x10];   // hkArray<hclAction const *,hkContainerHeapAllocator>, 0x68
    __declspec(align(4)) uint8_t m_targetPlatform[0x4];   // hkEnum<enum hclClothData::Platform,unsigned int>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    const hclClothState *getClothState(unsigned int) const;
    int findMeshBufferIndex(const char *, int, int) const;
    int findClothState(const char *) const;
    void addAction(const hclAction *);
};   // 0x80
