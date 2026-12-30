// hkbSequence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;
class hkbEvent;
class hkbSymbolIdMap;

class hkClass;
class hkbSequence : public hkbModifier
{
public:
    virtual ~hkbSequence();
    virtual void activate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    void setVariableIdMap(hkbSymbolIdMap *);
    void setEventIdMap(hkbSymbolIdMap *);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    __declspec(align(8)) uint8_t m_eventSequencedData[0x10];   // hkArray<hkbEventSequencedData *,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_realVariableSequencedData[0x10];   // hkArray<hkbRealVariableSequencedData *,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_boolVariableSequencedData[0x10];   // hkArray<hkbBoolVariableSequencedData *,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_intVariableSequencedData[0x10];   // hkArray<hkbIntVariableSequencedData *,hkContainerHeapAllocator>, 0x88
    int m_enableEventId;   // 0x98
    int m_disableEventId;   // 0x9c
    __declspec(align(8)) uint8_t m_stringData[0x8];   // hkRefPtr<hkbSequenceStringData>, 0xa0
    __declspec(align(8)) uint8_t m_variableIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0xa8
    __declspec(align(8)) uint8_t m_eventIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0xb0
    __declspec(align(8)) uint8_t m_nextSampleEvents[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xb8
    __declspec(align(8)) uint8_t m_nextSampleReals[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xc8
    __declspec(align(8)) uint8_t m_nextSampleBools[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xd8
    __declspec(align(8)) uint8_t m_nextSampleInts[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xe8
    float m_time;   // 0xf8
    hkBool m_isEnabled;   // 0xfc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x100
