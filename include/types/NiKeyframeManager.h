// NiKeyframeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiObject;
class NiRTTI;
class NiSequence;
class NiStream;

class NiKeyframeManager : public NiTimeController
{
public:
    virtual ~NiKeyframeManager();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    bool Add(NiSequence *);
    bool Add(const char *, const char *, unsigned int);

    __declspec(align(8)) uint8_t m_kMap[0x28];   // NiTStringPointerMap<NiPointer<NiSequence> >, 0x48
};   // 0x70
