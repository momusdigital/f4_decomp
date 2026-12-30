// BSGFxShaderFXTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/NiRect.h"
#include "shared/UIShaderColors.h"

struct ApplyColorUpdateEvent;
struct GameColorData;
class NiColor;

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~BSGFxShaderFXTarget();
    virtual void AppendShaderFXInfos();
    void EnableShadedBackground(const NiColor &, float);
    void EnableShadedBackground(int, float);
    void EnableVerticalGradient();
    void SetBackgroundEnabled(bool);
    void SetToHUDColor(bool);
    void CreateAndSetFiltersToHUD(int, float);
    void CreateAndSetFiltersToColor(unsigned int, unsigned int, unsigned int, float);
    void CreateAndSetFiltersToColor(const NiColor &, float);
    bool ShouldProvideQuads() const;
    static void SetGameColors(const GameColorData &);
    virtual int ProcessEvent(const ApplyColorUpdateEvent &, BSTEventSource<ApplyColorUpdateEvent> *);
    NiRect<float> GetScreenSpaceBounds() const;
    void EnableColorMultipliers(const NiColor &, float);
    void ApplyBackgroundColorFromType();

    UIShaderColors ShaderFX;   // 0x58
    BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator> ShaderFXObjectsA;   // 0x90
    int eHUDColorType;   // 0xa8
    int eBackgroundColorType;   // 0xac

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetFlashObjectShadedBackgroundSettings();
    NiColor GetColorMultipliersFromType();
};   // 0xb0
