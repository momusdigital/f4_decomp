// NiSequence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "shared/NiTPrimitiveArray.h"

class NiRTTI;
class NiStream;
class NiTextKeyExtraData;
class NiTransformController;

class NiObject;
class NiSequence : public NiObject
{
public:
    virtual ~NiSequence();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static void CreateFromKFFile(const NiStream &, unsigned int, NiPointer<NiSequence> &, const char *);
    static void CreateFromKFFile(const char *, unsigned int, NiPointer<NiSequence> &, const char *);
    const char *GetName() const;
    const char *GetObjectName(unsigned int);
    NiTransformController *GetController(unsigned int);
    NiTextKeyExtraData *GetTextKeys() const;
    void SetName(const char *);

    char *m_pcName;   // 0x10
    NiTPrimitiveArray<char *> m_kObjectName;   // 0x18
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;   // 0x30
    NiPointer<NiTextKeyExtraData> m_spTextKeys;   // 0x48
    unsigned int m_uiTextKeyReference;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    unsigned int AddNameControllerPair(const char *, NiTransformController *);
};   // 0x58
