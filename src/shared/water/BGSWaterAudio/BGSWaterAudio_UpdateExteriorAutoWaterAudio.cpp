#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <float.h>
#include <new>
#include "types/TESObjectLAND.h"
#include "BSSoundHandle.h"

class BGSWaterAudio : public BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer> {
public:
    void UpdateExteriorAutoWaterAudio();
};

struct COORD_DATA {
    float fX, fY, fBlockX, fBlockY;
    int iBlockX, iBlockY, iBlockIndex;
    float fFracX, fFracY;
    int iCellX, iCellY, iCellBlockIndex;
    NiPoint3 kPoint;
    int iClosestVertex, aiVertex[3];
    bool bUpperTriangle, bSwapAxes;
};


class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};
class BGSSoundDescriptorForm {
public:
    char form[0x20];
    BSISoundDescriptor descriptor;
    float GetMaxAudibleDistance() const;
};
class TESWaterForm {
public:
    char waterProperties[0xa8];
    BGSSoundDescriptorForm* pWaterSound;
    BGSSoundDescriptorForm* GetWaterSound() const { return pWaterSound; }
    bool GetSoundDirectional() const;
};

class TESObjectCELL {
public:
    char cellData[0x40];
    unsigned short sCellFlags;
    bool TestFlag(unsigned bit) const { return ((sCellFlags >> bit) & 1) != 0; }
    TESWaterForm* GetWaterType() const;
    bool IsPointInCellExterior(const NiPoint3&);
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3&) const;
};
class TES {
public:
    char worldData[0x58];
    TESObjectCELL* pInteriorCell;
    TESWorldSpace* GetWorldSpace() const;
};


class BSAudio;
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3&) const;
    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned,
                        BSISoundDescriptor::ExtraResolutionData*);
};
class BSAudio : public BSAudioManager {};
extern BSAudio& BSAudioManager_QInstance(); // BSAudioManager::QPlatformInstance
extern const NiPoint3& BSAudioManager_GetListenerPosition(const BSAudioManager*); // GetListenerFront
extern unsigned int BSSoundHandle_IsValid(const BSSoundHandle*); // GetSoundType
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }

template<> class BSTSmallArrayHeapAllocator<108> {
public:
    unsigned capacity;
    union {
        NiPoint3* heap;
        unsigned char local[108];
    };
    NiPoint3* QBuffer() {
        return capacity & 0x80000000 ? reinterpret_cast<NiPoint3*>(local) : heap;
    }
};
typedef BSTSmallArrayHeapAllocator<108> WaterAllocator;
struct WaterSamples : BSTArray<NiPoint3, WaterAllocator> {
    __forceinline void Add(const NiPoint3& point) {
        BSTArrayAllocatorFunctor<WaterAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity & 0x7fffffff, sizeof(NiPoint3));
        if (index != UINT32_MAX)
            new (QBuffer() + index) NiPoint3(point);
    }
};

struct SampleFilter {
    const NiPoint3& listener;
    float& maxDistance;
    NiPoint3*& farthest;
    NiPoint3& location;
    float& radiusSquared;
};
struct FarthestFilter { NiPoint3*& farthest; };
// ConditionalRemove receives each set of captures by address.
extern void BSTArray_ConditionalRemove_lambda_65388e11(WaterSamples*, const SampleFilter&, bool);
extern void BSTArray_ConditionalRemove_lambda_aa0ff58c(WaterSamples*, const FarthestFilter&, bool);
extern void EndSoundsIfPlaying(); // EndSoundsIfPlaying

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern TES* tes_2;
extern bool bExtWaterAudEnabled;
extern unsigned uiWaterAudioAxisSamplePoints_uValue_str, uiCurrXSample, uiCurrYSample, uiWaterAudioSamplePointsToUse_uValue_str;
extern WaterSamples WaterPointsA;
extern BGSSoundDescriptorForm* pLastAutowaterSound;
extern NiPoint3 LastPosition;
extern BSSoundHandle hAWSound, hAWSound2D;
extern unsigned short uiWaterAudioAmbientAttenuation_uValue_str;
extern float fWaterAudioFadeInSeconds_uValue_str;

// src: PC_PDB_2019 0x1407d3300
void BGSWaterAudio::UpdateExteriorAutoWaterAudio()
{
    MemoryContext context(0x2f);
    TESWorldSpace* world = tes_2->GetWorldSpace();
    if (!bExtWaterAudEnabled || tes_2->pInteriorCell || !world) {
        EndSoundsIfPlaying();
        return;
    }

    const NiPoint3& listener = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
    TESObjectCELL* cell = world->GetCellFromWorldCoord(listener);
    TESWaterForm* water = cell ? cell->GetWaterType() : nullptr;
    BGSSoundDescriptorForm* sound = water ? water->GetWaterSound() : nullptr;
    if (!sound)
        return;

    float radius = sound->GetMaxAudibleDistance();
    float diameter = radius * 2.0f;
    float step = diameter / (uiWaterAudioAxisSamplePoints_uValue_str - 1);
    bool directional = water->GetSoundDirectional();
    float offset = -1.0f * radius;
    NiPoint3 waterLocation;
    // Keep the sample alive through filtering before advancing the grid cursor.
    {
        NiPoint3 samplePoint;
        samplePoint.x = listener.x + (offset + uiCurrXSample * step);
        samplePoint.y = listener.y + (offset + uiCurrYSample * step);
        samplePoint.z = FLT_MAX;
        waterLocation = NiPoint3::ZERO;
        if (!cell->IsPointInCellExterior(samplePoint))
            cell = world->GetCellFromWorldCoord(samplePoint);

        if (cell && cell->TestFlag(1)) {
            TESObjectLAND* land = cell->GetLand();
            COORD_DATA coord;
            if (land && land->GetCoordData(&coord, samplePoint, 0) &&
                land->GetLandHeight(coord.iBlockIndex, coord.iClosestVertex, samplePoint.z) &&
                samplePoint.z <= cell->GetExteriorWaterHeight())
                WaterPointsA.Add(samplePoint);

            if (pLastAutowaterSound != sound) {
                EndSoundsIfPlaying();
                pLastAutowaterSound = sound;
            }
        }

        if (WaterPointsA.size) {
            float count = float(WaterPointsA.size);
            NiPoint3* pmaxPnt = nullptr;
            float fmaxSqrDist = FLT_MIN;
            float fsqWaterRadius = radius * radius;
            SampleFilter filter = { listener, fmaxSqrDist, pmaxPnt, waterLocation, fsqWaterRadius };
            BSTArray_ConditionalRemove_lambda_65388e11(&WaterPointsA, filter, true);
            if (pmaxPnt && WaterPointsA.size > uiWaterAudioSamplePointsToUse_uValue_str) {
                FarthestFilter remove = { pmaxPnt };
                BSTArray_ConditionalRemove_lambda_aa0ff58c(&WaterPointsA, remove, false);
            }
            waterLocation *= 1.0f / count;

            BSSoundHandle& direct = hAWSound;
            BSSoundHandle& ambient = hAWSound2D;
            if (!static_cast<uint8_t>(BSSoundHandle_IsValid(&direct)) && directional) {
                float distance = BSAudioManager_QInstance().GetListenerDistance(waterLocation);
                BSAudioManager_QInstance().GetSoundHandle(direct, sound->descriptor, distance, 1, nullptr);
            } else {
                waterLocation += LastPosition;
                waterLocation *= 0.5f;
            }

            if (!static_cast<uint8_t>(BSSoundHandle_IsValid(&ambient))) {
                float distance = BSAudioManager_QInstance().GetListenerDistance(waterLocation);
                BSAudioManager_QInstance().GetSoundHandle(ambient, sound->descriptor, distance, 6, nullptr);
                if (directional)
                    ambient.SetStaticAttenuation(uiWaterAudioAmbientAttenuation_uValue_str);
            }

            direct.SetPosition(waterLocation);
            ambient.SetPosition(waterLocation);
            LastPosition = waterLocation;
            float volume = float(WaterPointsA.size) / (2 * uiWaterAudioAxisSamplePoints_uValue_str);
            ambient.SetVolume(volume);
            direct.SetVolume(1.0f - volume);
            if (!direct.IsPlaying())
                direct.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fWaterAudioFadeInSeconds_uValue_str));
            if (!ambient.IsPlaying())
                ambient.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fWaterAudioFadeInSeconds_uValue_str));
        } else {
            EndSoundsIfPlaying();
        }
    }

    uiCurrXSample = (uiCurrXSample + 1) % uiWaterAudioAxisSamplePoints_uValue_str;
    if (!uiCurrXSample)
        uiCurrYSample = (uiCurrYSample + 1) % uiWaterAudioAxisSamplePoints_uValue_str;
}
