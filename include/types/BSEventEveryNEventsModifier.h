// BSEventEveryNEventsModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbContext;
class BSEventEveryNEventsModifier : public hkbModifier
{
public:
    virtual ~BSEventEveryNEventsModifier();

    hkbEventProperty m_eventToCheckFor;   // 0x58
    hkbEventProperty m_eventToSend;   // 0x68
    signed char m_numberOfEventsBeforeSend;   // 0x78
    signed char m_minimumNumberOfEventsBeforeSend;   // 0x79
    hkBool m_randomizeNumberOfEvents;   // 0x7a
    int m_numberOfEventsSeen;   // 0x7c
    signed char m_calculatedNumberOfEventsBeforeSend;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ChooseNewRandomNumber(const hkbContext &);
};   // 0x88
