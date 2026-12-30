// NiDefaultAVObjectPalette: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiAVObjectPalette.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual ~NiDefaultAVObjectPalette();
    virtual void SetScene(NiAVObject *);
    virtual NiAVObject *GetScene();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual NiAVObject *GetAVObject(const BSFixedString &);
    virtual void SetAVObject(const BSFixedString &, NiAVObject *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void ResetAndFillFromScenegraph();
    unsigned int GetObjectCount();

    __declspec(align(8)) uint8_t m_kHash[0x30];   // BSTHashMap<BSFixedString,NiAVObject *,BSTDefaultScatterTable>, 0x10
    NiAVObject *m_pkScene;   // 0x40
};   // 0x48
