// hkbBehaviorGraphData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkReferencedObject;
class hkbBehaviorGraphStringData;
class hkbEventInfo;
class hkbVariableValueSet;

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorGraphData();
    hkbBehaviorGraphStringData *getStringData();
    void setStringData(hkbBehaviorGraphStringData *);
    hkbEventInfo getEventInfo(int);
    int addVariableObject(const char *, hkReferencedObject *);
    void removeLastVariable();
    int addCharacterProperty(const char *, int);

    __declspec(align(8)) uint8_t m_attributeDefaults[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_variableInfos[0x10];   // hkArray<hkbVariableInfo,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_characterPropertyInfos[0x10];   // hkArray<hkbVariableInfo,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_eventInfos[0x10];   // hkArray<hkbEventInfo,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_variableBounds[0x10];   // hkArray<hkbVariableBounds,hkContainerHeapAllocator>, 0x50
    hkbVariableValueSet *m_variableInitialValues;   // 0x60
    __declspec(align(8)) uint8_t m_stringData[0x8];   // hkRefPtr<hkbBehaviorGraphStringData>, 0x68
};   // 0x70
