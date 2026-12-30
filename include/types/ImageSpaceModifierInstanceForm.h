// ImageSpaceModifierInstanceForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/ImageSpaceModifierInstance.h"

class BSFixedString;
class NiAVObject;
class TESImageSpaceModifier;

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance
{
public:
    virtual ~ImageSpaceModifierInstanceForm();
    bool StartTransition(TESImageSpaceModifier *, float, float, NiAVObject *);
    static ImageSpaceModifierInstanceForm *CreateInstance(const BSFixedString &);
    static ImageSpaceModifierInstanceForm *Trigger(const BSFixedString &);
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *, float, NiAVObject *);
    static ImageSpaceModifierInstanceForm *TriggerIfNotActive(TESImageSpaceModifier *, float, NiAVObject *);
    static void Stop(const BSFixedString &);
    static void Stop(TESImageSpaceModifier *);
    static ImageSpaceModifierInstanceForm *TriggerCrossFade(TESImageSpaceModifier *, float);
    static void UpdateCrossFade();
    static void StopCrossFade(float);

    TESImageSpaceModifier *pImageSpaceMod;   // 0x28
    TESImageSpaceModifier *pLastImageSpaceMod;   // 0x30
    float fLastStrength;   // 0x38
    NiPointer<NiAVObject> spLastTarget;   // 0x40
    float fTransitionTime;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm *);
    static void SetPreviousCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm *);
};   // 0x50
