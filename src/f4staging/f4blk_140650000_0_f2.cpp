// src/f4staging/f4blk_140650000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140650190
namespace f4m_140650190 {
struct WeatherWind {
  unsigned char weatherData[0xa6c];
  unsigned char speed;
  unsigned char weatherSettings[0x10];
  unsigned char direction, directionRange, turbulence;
};
struct Sky {
  unsigned char sceneAndClimate[0x48];
  WeatherWind *currentWeather, *lastWeather;
  unsigned char skyLighting[0x31c - 0x58];
  float windSpeed, windAngle, windTurbulence;
  float fogDistances[8], fogHeight, fogPower, fogClamp, fogHighDensityScale;
  float currentGameHour, lastWeatherUpdate, currentWeatherPct;
  float lastWindDirection, lastWindDirectionRange;
  unsigned mode;
  unsigned char skySoundAndFlash[0x394 - 0x370];
  unsigned flags;
  void UpdateWind();
};
struct WeatherUpdateState {
  unsigned char state[0x360];
  unsigned flags;
};
extern WeatherUpdateState *DAT_145a73360;
extern float DAT_143718f78, DAT_143718f60, DAT_143718fa8, DAT_143718f90;
extern float DAT_1438c5094, DAT_1438c509c, DAT_146721ad8, DAT_1438c5098,
    DAT_146721ad4;
extern const float DAT_143718bf0, DAT_143718bf4;
extern float FUN_141b12e50(float low, float high);

// src: Sky weather and wind fields in the public class layout.
void Sky::UpdateWind() {
  if (!currentWeather || mode != 3)
    return;
  float oldSpeed = windSpeed;
  windSpeed = currentWeather->speed / 255.0f;
  if (lastWeather) {
    windSpeed *= currentWeatherPct;
    windSpeed += (lastWeather->speed / 255.0f) * (1.0f - currentWeatherPct);
  }
  if (oldSpeed != windSpeed) {
    flags |= 0x100000;
    DAT_1438c5094 = windSpeed;
  }
  float oldTurbulence = windTurbulence;
  windTurbulence = currentWeather->turbulence / 255.0f;
  if (lastWeather) {
    windTurbulence *= currentWeatherPct;
    windTurbulence +=
        (lastWeather->turbulence / 255.0f) * (1.0f - currentWeatherPct);
  }
  if (oldTurbulence != windTurbulence || oldSpeed != windSpeed) {
    flags |= 0x100000;
    DAT_1438c509c = (1.0f - windTurbulence) * DAT_143718f60 +
                    windTurbulence * DAT_143718f78;
    DAT_146721ad8 =
        ((1.0f - windTurbulence) + windTurbulence * DAT_143718fa8) * windSpeed;
    DAT_1438c5098 =
        ((1.0f - windTurbulence) + windTurbulence * DAT_143718f90) * windSpeed;
  }
  float direction = currentWeather->direction / 255.0f * 360.0f;
  float range = currentWeather->directionRange / 255.0f * 180.0f;
  if (((flags & 3) > 0) ||
      (static_cast<unsigned char>(DAT_145a73360->flags >> 1) & 1) ||
      direction != lastWindDirection || range != lastWindDirectionRange) {
    lastWindDirection = direction;
    lastWindDirectionRange = range;
    float offset = range * 0.5f;
    if (offset > 0.0f) {
      float deviation = offset;
      float low = direction - offset, high = direction + offset;
      for (int sample = 0; sample < 4; ++sample) {
        float change = FUN_141b12e50(low, high) - direction;
        float absolute = fabsf(change);
        if (absolute < deviation) {
          deviation = absolute;
          offset = change;
        }
      }
    } else {
      offset = 0.0f;
    }
    float angle = (direction + offset) * DAT_143718bf4;
    if (angle >= DAT_143718bf0)
      angle -= DAT_143718bf0;
    else if (angle < 0.0f)
      angle += DAT_143718bf0;
    flags |= 0x100000;
    windAngle = angle;
    DAT_146721ad4 = windAngle;
  }
}
}   // namespace f4m_140650190

// @f4 0x140650510
namespace f4m_140650510 {
class MagicItem;
class TESBoundObject;
class BSISoundDescriptor;

void FUN_140402290(TESObjectREFR*, MagicItem*, TESObjectREFR*, TESBoundObject*);

class TESWeather {
public:
    enum SpellContext { kLightning };

    MagicItem* CheckApplySpell(SpellContext, float) const;

    uint8_t pad00[0xa72];
    uint8_t soundFadeIn;
    uint8_t soundFadeOut;
    uint8_t lightningFadeIn;
    uint8_t lightningFadeOut;
    uint8_t lightningFrequency;
};

class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool Release(bool);

private:
    uint8_t pad00[8];
};

class SkySound : public BSSoundHandle {
public:
    void Play(float);

    TESWeather* weather;
    BSISoundDescriptor* descriptor;
    uint32_t kind;
    uint32_t nextPlayTick : 31;
    uint32_t markedForRemoval : 1;
};

typedef BSSimpleList<SkySound*> SkySoundList;

struct WeatherSoundState {
    uint8_t pad00[0x360];
    uint32_t flags;
    bool IsWeatherAudio() const { return (flags >> 1) & 1; }
};

class Sky {
public:
    void UpdateSound();
    void ActivateWeatherSounds(const TESWeather*);

private:
    uint8_t pad00[0x48];
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    uint8_t pad58[0x308];
    float fCurrentWeatherPct;
    uint8_t pad364[8];
    uint32_t eMode;
    SkySoundList* pSkySoundList;
    float fFlash;
    uint64_t uiFlashTime;
    uint8_t pad388[12];
    uint32_t uiFlags;
};

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int);
}

uint8_t FUN_141ac81f0(BSSoundHandle*);
void FUN_141ac8110(BSSoundHandle*);
__declspec(noalias) void FUN_140656e00(SkySoundList*);
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

extern const float DAT_142c48d60;
extern const float DAT_142c4b194;
extern const float DAT_142c5b73c;
extern const float DAT_142c66f24;
extern uint8_t DAT_1459db988;
extern bool DAT_1459dba18;
extern WeatherSoundState* DAT_145a73360;
extern TESObjectREFR* DAT_145aa4388;
extern uint64_t DAT_145b5b6d8;

// src: PC_PDB_2019 0x140650510
void Sky::UpdateSound()
{
    SkySoundList* link = pSkySoundList;

    if (DAT_1459dba18) {
        SkySoundList* memKept = static_cast<SkySoundList*>(
            MemoryManager::Instance().Allocate(sizeof(SkySoundList), 0, false));
        SkySoundList* kept;
        if (memKept) {
            memKept->m_item = 0;
            memKept->m_pkNext = 0;
            kept = memKept;
        } else {
            kept = 0;
        }

        SkySoundList oldHandleList;
        oldHandleList.m_item = 0;
        oldHandleList.m_pkNext = 0;

        for (; link && link->m_item; link = link->m_pkNext) {
            SkySound* sound = link->m_item;
            if (sound->markedForRemoval > 0) {
                if (sound->kind == 3)
                    --DAT_1459db988;
                sound->Release(true);
                MemoryManager::Instance().Deallocate(sound, false);
            } else {
                if (kept->m_item) {
                    SkySoundList* memDisp = static_cast<SkySoundList*>(
                        MemoryManager::Instance().Allocate(sizeof(SkySoundList), 0, false));
                    SkySoundList* displaced;
                    if (memDisp) {
                        SkySound* prevItem = kept->m_item;
                        memDisp->m_pkNext = 0;
                        memDisp->m_item = prevItem;
                        displaced = memDisp;
                    } else {
                        displaced = 0;
                    }
                    displaced->m_pkNext = kept->m_pkNext;
                    kept->m_pkNext = displaced;
                }
                kept->m_item = sound;
            }
        }

        for (link = &oldHandleList; link && link->m_item;) {
            SkySound* sound = link->m_item;
            link = link->m_pkNext;
            if (FUN_141ac81f0(sound)) {
                bool found = false;
                SkySoundList* candidate = kept;
                do {
                    if (!candidate || !candidate->m_item)
                        break;
                    if (candidate->m_item->descriptor == sound->descriptor)
                        found = true;
                    candidate = candidate->m_pkNext;
                } while (!found);
                if (found)
                    continue;
                sound->Release(true);
            }
            MemoryManager::Instance().Deallocate(sound, false);
        }

        SkySoundList* head;
        do {
            head = pSkySoundList;
            oldHandleList.m_item = 0;
            while (head->m_pkNext) {
                SkySoundList* next = head->m_pkNext->m_pkNext;
                head->m_pkNext->m_pkNext = 0;
                SkySoundList* removed = head->m_pkNext;
                if (removed) {
                    FUN_140656e00(removed);
                    MemoryManager::Instance().Deallocate(removed, false);
                }
                head->m_pkNext = next;
            }
            head->m_item = 0;
        } while (head->m_item);

        SkySoundList* previousList = pSkySoundList;
        if (previousList) {
            FUN_140656e00(previousList);
            MemoryManager::Instance().Deallocate(previousList, false);
        }

        pSkySoundList = kept;
        link = kept;
        DAT_1459dba18 = false;
        FUN_140656e00(&oldHandleList);
     }

    if ((uiFlags & 3u) > 0 || DAT_145a73360->IsWeatherAudio())
        ActivateWeatherSounds(pCurrentWeather);

    if (link) {
        const float fullVolume = DAT_142c48d60;
        const float fadeOutOffset = DAT_142c4b194;
        const float fadeScale = DAT_142c5b73c;
        const float fadeMultiplier = DAT_142c66f24;

        do {
            SkySound* sound = link->m_item;
            if (!sound)
                break;
            if (!FUN_141ac81f0(sound))
                continue;

            if (eMode - 2u <= 1u) {
                TESWeather* weather = sound->weather;
                TESWeather* current = pCurrentWeather;
                if (weather == current || weather == pLastWeather) {
                    if (sound->kind == 3) {
                        if (!sound->IsPlaying()) {
                            const uint32_t tick = static_cast<uint32_t>(GetTickCount64());
                            if (tick > sound->nextPlayTick) {
                                sound->nextPlayTick = tick + 30u;
                                const uint32_t roll = BSRandom::UnsignedInt(0xffffffffu);
                                const uint32_t interval =
                                    static_cast<uint32_t>(DAT_1459db988) *
                                    static_cast<uint32_t>(sound->weather->lightningFrequency);
                                if (roll % interval == 0) {
                                    float volume;
                                    if (sound->weather == pCurrentWeather) {
                                        const float start = static_cast<float>(pCurrentWeather->lightningFadeIn)
                                            * fadeScale * fadeMultiplier;
                                        const float pct = fCurrentWeatherPct;
                                        if (!(pct >= start))
                                            continue;
                                        volume = (pct - start) / (fullVolume - start);
                                    } else {
                                        const float pct = fCurrentWeatherPct;
                                        const float end = static_cast<float>(pLastWeather->lightningFadeOut)
                                            * fadeScale * fadeMultiplier + fadeOutOffset;
                                        if (pct >= end)
                                            continue;
                                        volume = fullVolume - pct / end;
                                    }

                                    if (volume != 0.0f) {
                                        sound->Play(volume);
                                        fFlash = volume;
                                        uiFlashTime = DAT_145b5b6d8;
                                        MagicItem* spell = pCurrentWeather->CheckApplySpell(
                                            TESWeather::kLightning, volume);
                                        if (spell) {
                                            TESObjectREFR* target = DAT_145aa4388;
                                            FUN_140402290(target, spell, target, 0);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        float volume;
                        float otherVolume;

                        if (sound->kind == 1) {
                            const float start = static_cast<float>(current->soundFadeIn)
                                * fadeScale * fadeMultiplier;
                            const float end = pLastWeather
                                ? static_cast<float>(pLastWeather->soundFadeOut)
                                    * fadeScale * fadeMultiplier + fadeOutOffset
                                : 0.0f;

                            if (weather == current) {
                                const float pct = fCurrentWeatherPct;
                                if (!(pct >= start))
                                    volume = 0.0f;
                                else
                                    volume = (pct - start) / (fullVolume - start);
                                if (!(pct >= end))
                                    otherVolume = fullVolume - pct / end;
                                else
                                    otherVolume = 0.0f;
                            } else {
                                const float pct = fCurrentWeatherPct;
                                if (!(pct >= end))
                                    volume = fullVolume - pct / end;
                                else
                                    volume = 0.0f;
                                if (!(pct >= start))
                                    otherVolume = 0.0f;
                                else
                                    otherVolume = (pct - start) / (fullVolume - start);
                            }
                        } else if (weather == current) {
                            volume = fCurrentWeatherPct;
                            otherVolume = fullVolume - volume;
                        } else {
                            otherVolume = fCurrentWeatherPct;
                            volume = fullVolume - otherVolume;
                        }

                        TESWeather* otherWeather = weather == current ? pLastWeather : current;
                        bool found = false;
                        for (SkySoundList* candidate = pSkySoundList;
                             candidate && candidate->m_item; candidate = candidate->m_pkNext) {
                            if (candidate->m_item->descriptor == sound->descriptor &&
                                candidate->m_item->weather == otherWeather) {
                                found = true;
                                break;
                            }
                        }
                        if (!found || volume >= otherVolume)
                            sound->Play(volume);
                    }
                    continue;
                }
            }

            if (sound->IsPlaying()) {
                TESWeather* otherWeather = pCurrentWeather;
                if (sound->weather == otherWeather)
                    otherWeather = pLastWeather;

                bool found = false;
                for (SkySoundList* candidate = pSkySoundList;
                     candidate && candidate->m_item; candidate = candidate->m_pkNext) {
                    if (candidate->m_item->descriptor == sound->descriptor &&
                        candidate->m_item->weather == otherWeather) {
                        found = true;
                        break;
                    }
                }
                if (!found)
                    FUN_141ac8110(sound);
            }

            sound->markedForRemoval = 1;
            DAT_1459dba18 = true;
        } while ((link = link->m_pkNext) != 0);
    }
}
}   // namespace f4m_140650510

// @f4 0x140650bf0
namespace f4m_140650bf0 {
class NiObject : public NiRefObject {
};

class NiAVObject : public NiObject {
};

class NiNode : public NiAVObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void Unk_0d();
    virtual void Unk_0e();
    virtual void Unk_0f();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1a();
    virtual void Unk_1b();
    virtual void Unk_1c();
    virtual void Unk_1d();
    virtual void Unk_1e();
    virtual void Unk_1f();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2a();
    virtual void Unk_2b();
    virtual void Unk_2c();
    virtual void Unk_2d();
    virtual void Unk_2e();
    virtual void Unk_2f();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
    virtual void Unk_3b();
    virtual void Unk_3c();
    virtual void DetachChild(NiAVObject* apChild);                     // +0x1e8
};

class BSMultiBoundNode : public NiNode {
};

template <class T>
class NiPointer {
public:
    __forceinline NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kSkinned = 0x1f,
        kTempRefraction = 0x20,
        kZBufferTest = 0x2d,
        kNone = 0x40
    };
    static bool SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abValue, bool abRecurseChildren, EShaderPropertyFlag aeSkipFlag);
};

class BSEffectShaderProperty {
public:
    static void SetBaseColorAlphaRecurse(NiAVObject* apObject, float afAlpha);
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual const char* GetModel();

    const char* QModel() { return GetModel(); }

    BSFixedString cModel;
};

class TESWeather {
public:
    char pad_0000[0xa77];
    uint8_t cFlags;
    char pad_0a78[0x500];
    TESModel Aurora;
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : uiLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
                         bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}

            uint32_t uiLODFadeMult;
            uint32_t uiLoadLevel;
            uint8_t bPrepareAfterLoad : 1;
            uint8_t bFaceGenModel : 1;
            uint8_t bUseErrorMarker : 1;
            uint8_t bPerformProcess : 1;
            uint8_t bCreateFadeNode : 1;
            uint8_t bLoadTextures : 1;
        };
    };
}

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits {
    public:
        struct CArgs;
    };

    template <class T, class Args>
    class Entry {
    public:
        bool IsLoaded() const
        {
            uint32_t uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }

        char pad_00[0xc];
        volatile uint32_t uiCtrl;
        char pad_10[0x10];
        T Data;
    };

    template <class EntryT, class DB>
    class RHandleType {
    public:
        RHandleType& operator=(EntryT* apEntry);

        EntryT* pEntry;
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSModelDB {
    BSResource::ErrorCode Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

inline const char* GetModelOf(TESWeather* apWeather) { return apWeather->Aurora.GetModel(); }

class Sky {
public:
    virtual ~Sky();

    void UpdateAurora();

    NiPointer<BSMultiBoundNode> spRoot;      // 0x08
    NiPointer<NiNode> spMoonsRoot;           // 0x10
    NiPointer<NiNode> spAuroraRoot;          // 0x18
    ModelHandle hAurora3d;                   // 0x20
    char pad_028[0x20];
    TESWeather* pCurrentWeather;             // 0x48
    TESWeather* pLastWeather;                // 0x50
    char pad_058[0x300];
    float fCurrentGameHour;                  // 0x358
    float fLastWeatherUpdate;                // 0x35c
    float fCurrentWeatherPct;                // 0x360
    char pad_364[0xac];
    float fAuroraInStart;                    // 0x410
    float fAuroraIn;                         // 0x414
    float fAuroraOutStart;                   // 0x418
    float fAuroraOut;                        // 0x41c
};

inline float ClampOpacity(float afValue, float afMin, float afMax)
{
    if (afValue > afMin) {
        if (!(afValue < afMax))
            return afMax;
    } else
        afValue = afMin;
    return afValue;
}

// src: PC_PDB_2019 (Sky::UpdateAurora, Shared/Sky/Sky.cpp)
void Sky::UpdateAurora()
{
    bool bCurrentHasAurora = pCurrentWeather->Aurora.cModel.QLength() != 0;
    bool bLastHasAurora = pLastWeather && pLastWeather->Aurora.cModel.QLength() != 0;
    bool bVisible = false;
    bool bSameAurora = bCurrentHasAurora && bLastHasAurora && pCurrentWeather->Aurora.QModel() == pLastWeather->Aurora.QModel();
    if (bCurrentHasAurora || bLastHasAurora) {
        const char* pModel = (bCurrentHasAurora ? pCurrentWeather : pLastWeather)->Aurora.GetModel();
        float fBlend = 1.0f;
        if (pLastWeather) {
            if (bCurrentHasAurora) {
                if (!bSameAurora)
                    fBlend = fCurrentWeatherPct;
            } else
                fBlend = 1.0f - fCurrentWeatherPct;
        }
        float fOpacity = 1.0f;
        if (!(pCurrentWeather->cFlags & 0x10)) {
            float fHour = fCurrentGameHour;
            if (!(fHour >= fAuroraInStart) && !(fHour <= fAuroraOut))
                fOpacity = 0.0f;
            else if (!(fHour > fAuroraIn) && !(fHour < fAuroraOutStart)) {
                if (!(fHour <= fAuroraInStart) && !(fHour >= fAuroraIn))
                    fOpacity = ClampOpacity((fHour - fAuroraInStart) / (fAuroraIn - fAuroraInStart), 0.0f, 1.0f);
                else
                    fOpacity = ClampOpacity((fHour - fAuroraOut) / (fAuroraOutStart - fAuroraOut), 0.0f, 1.0f);
            }
        }
        fOpacity *= fBlend;
        if (fOpacity > 0.0f) {
            bVisible = true;
            BSEffectShaderProperty::SetBaseColorAlphaRecurse(spAuroraRoot, fOpacity);
        }
        if (!spAuroraRoot && bVisible) {
            if (!hAurora3d.pEntry) {
                BSModelDB::DBTraits::ArgsType args;
                BSModelDB::Request(pModel, hAurora3d, args, 1);
            }
            if (hAurora3d.pEntry && hAurora3d.pEntry->IsLoaded()) {
                NiNode* pAurora = hAurora3d.pEntry->Data;
                if (pAurora) {
                    pAurora->IncRefCount();
                    spAuroraRoot = pAurora;
                    spRoot->AttachChild(spAuroraRoot, true);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kSkinned, true, false, BSShaderProperty::kNone);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kTempRefraction, false, false, BSShaderProperty::kNone);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kZBufferTest, true, false, BSShaderProperty::kNone);
                    BSEffectShaderProperty::SetBaseColorAlphaRecurse(spAuroraRoot, fOpacity);
                    hAurora3d = 0;
                    pAurora->DecRefCount();
                }
            }
        }
    }
    if (!bVisible) {
        if (spAuroraRoot)
            spRoot->DetachChild(spAuroraRoot);
        spAuroraRoot = 0;
        hAurora3d = 0;
    }
}
}   // namespace f4m_140650bf0
