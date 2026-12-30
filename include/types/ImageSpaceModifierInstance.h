// ImageSpaceModifierInstance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPointer.h"

class ImageSpaceModifierInstanceForm;
class NiAVObject;

class ImageSpaceModifierInstance : public NiObject
{
public:
    virtual ~ImageSpaceModifierInstance();
    virtual bool IsExpired();
    virtual void Apply();
    virtual void PrintInfo(char *);
    virtual ImageSpaceModifierInstanceForm *IsForm();
    void SetStrength(float);
    void UpdateAge();
    void SetTarget(NiAVObject *);
    void SetPermanent(bool);
    bool QFlagSet(int) const;
    void SetFlag(int, bool);
    static void Stop(ImageSpaceModifierInstance *);

    float fStrength;   // 0x10
    NiPointer<NiAVObject> spTarget;   // 0x18
    float fAge;   // 0x20
    unsigned int uiFlags;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QStrength() const;
    float QAge() const;
    bool QPermanent();
    unsigned int QFlags() const;
};   // 0x28
