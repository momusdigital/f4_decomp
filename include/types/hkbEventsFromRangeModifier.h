// hkbEventsFromRangeModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkStringPtr;
class hkbCharacter;
class hkbContext;

class hkbEventsFromRangeModifier : public hkbModifier
{
public:
    virtual ~hkbEventsFromRangeModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    float m_inputValue;   // 0x58
    float m_lowerBound;   // 0x5c
    __declspec(align(8)) uint8_t m_eventRanges[0x8];   // hkRefPtr<hkbEventRangeDataArray>, 0x60
    __declspec(align(8)) uint8_t m_wasActiveInPreviousFrame[0x10];   // hkArray<hkBool,hkContainerHeapAllocator>, 0x68
};   // 0x78
