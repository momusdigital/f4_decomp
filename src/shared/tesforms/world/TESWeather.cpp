// Functions of shared/tesforms/world/TESWeather in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <algorithm>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <stdlib.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/VtableObject.h"
#include "BSFixedString.h"
#include "shared/FixedString.h"
#include "types/TESImageSpace.h"
#include "types/BGSGodRays.h"
#include "types/BGSReferenceEffect.h"
#include "types/BGSLensFlare.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSDirectionalAmbientLightingColors.h"
#include "types/TESModel.h"
#include "enums/BSContainer.h"

// @f4 0x14048bd70  shared/tesforms/world/TESWeather.cpp:412
uint32_t WeatherUtils_AverageColors(uint32_t first, uint32_t second)
{
    uint32_t result = 0;
    uint32_t shift = 24;
    uint32_t mask;

    for (mask = 0xff000000; mask != 0; mask >>= 8)
    {
        uint32_t firstChannel = (first & mask) >> shift;
        uint32_t secondChannel = (second & mask) >> shift;
        uint32_t averaged = (firstChannel + secondChannel) >> 1;

        result = (result << 8) | averaged;
        shift -= 8;
    }

    return result;
}

// @f4 0x14048be80  shared/tesforms/world/TESWeather.cpp:1142
namespace ns_TESWeather_WeatherSoundList_FlushList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class TESWeather
{
public:
    struct WeatherSound;
    class WeatherSoundList : public BSSimpleList<WeatherSound*>
    {
    public:
        void FlushList();
    };
};

void BSSimpleList_TESWeather_WeatherSound_RemoveAll(BSSimpleList<TESWeather::WeatherSound*>* list, void (*fn)(void*, void*), void* context);

// src: PC_PDB_2019 0x14048be80
void TESWeather::WeatherSoundList::FlushList()
{
    BSSimpleList<WeatherSound*>* it = this;
    while (it && it->m_item)
    {
        WeatherSound* sound = it->m_item;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(sound, false);
        it = it->m_pkNext;
    }
    while (m_pkNext)
    {
        BSSimpleList<WeatherSound*>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<WeatherSound*>* node = m_pkNext;
        if (node)
        {
            BSSimpleList_TESWeather_WeatherSound_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(node, false);
        }
        m_pkNext = next;
    }
    m_item = 0;
}
}   // namespace ns_TESWeather_WeatherSoundList_FlushList

// @f4 0x14048bf70  shared/tesforms/world/TESWeather.cpp:1290
namespace ns_TESWeather_SpellData_LoadFrom {
struct ScrapStreamer
{
    const uint8_t* BufferA;
    size_t bufferSize;
    const uint8_t* pLoc;
    uint16_t usVersion;

    void ReadByte(uint8_t& value)
    {
        value = *pLoc++;
    }

    void ReadProperties(uint8_t (&properties)[4])
    {
        ReadByte(properties[0]);
        ReadByte(properties[1]);
        ReadByte(properties[2]);
        ReadByte(properties[3]);
    }

    void ReadId(uint32_t& id)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&id);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct SpellData
{
    uint64_t pSpell;
    uint8_t properties[4];
    void LoadFrom(ScrapStreamer* reader);
};

void SpellData::LoadFrom(ScrapStreamer* arStreamer)
{
    uint32_t uispellFormID = 0;
    if (arStreamer->usVersion >= 130)
    {
        arStreamer->ReadId(uispellFormID);
        arStreamer->ReadProperties(properties);
    }
    else
    {
        arStreamer->ReadId(uispellFormID);
        arStreamer->pLoc += 4;
        arStreamer->ReadProperties(properties);
    }
    pSpell = uispellFormID;
}
}   // namespace ns_TESWeather_SpellData_LoadFrom

// @f4 0x14048c060  shared/tesforms/world/TESWeather.cpp:1197
uint64_t TESWeather_CheckApplySpell(uint64_t self, uint64_t aeContext, float afData)
{
    uint64_t result;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(aeContext)) >= static_cast<int32_t>(2))) {
        const float value181 = *reinterpret_cast<const float*>(self + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aeContext)))) + 0xdb + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aeContext)))) + 0xdb) * 8));
        if (!(!(afData >= value181))) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(self + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aeContext)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aeContext))))) * 8) + 0xda8);
            result = value271;
        } else {
            result = static_cast<uint64_t>(0);
        }
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}

// @f4 0x14048c090  shared/tesforms/world/TESWeather.cpp:109
namespace ns_TESWeather_ctor {
extern void* const TESWeather_vftable[];
extern void* const TESTexture1024_vftable[];

struct TESTexture1024
{
    void* const* vtable;
    const char* TextureName;
};

struct WeatherArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct WeatherArrayCount
{
    uint32_t count;
};



class TESFileArray;
struct TESWeather
{
    void* const* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* formData;
    TESTexture1024 cloudTextures[32];
    uint8_t cloudSpeeds[2][32];
    uint32_t cloudColors[32][8];
    float cloudAlphas[32][8];
    uint32_t uiCloudLayerDisabledBits;
    float fogSettings[23];
    uint32_t weatherColors[16][8];
    uint32_t imageSpaceColors[3][8];
    float cloudScales[32];
    WeatherArrayStorage firstArray;
    WeatherArrayStorage secondArray;
    void* soundList_m_item;
    void* soundList_m_pkNext;
    WeatherArrayStorage SkyStaticsA;
    WeatherArrayCount effectCount;
    uint32_t effectFlags;
    uint32_t uiNumCloudLayers;
    void* colorModifiers[16];
    BGSDirectionalAmbientLightingColors ambientColors[8];
    TESModel Aurora;

    TESWeather* TESWeather_ctor();
};

void TESForm_ctor(TESWeather* form);
void TESTexture_ctor(TESTexture1024* texture);
void BSTArrayHeapAllocator_ctor(WeatherArrayStorage* storage);
void BSTArrayBase_ctor(WeatherArrayCount* size);
void BGSDirectionalAmbientLightingColors_ctor(BGSDirectionalAmbientLightingColors* colors);
void TESModel_ctor(TESModel* model);
void TESWeather_InitializeData(TESWeather* weather);

TESWeather* TESWeather::TESWeather_ctor()
{
    TESForm_ctor(this);
    this->vtable = TESWeather_vftable;
    char* component = reinterpret_cast<char*>(cloudTextures);
    int remaining = 31;
    do
    {
        TESTexture1024* texture = reinterpret_cast<TESTexture1024*>(component);
        TESTexture_ctor(texture);
        texture->vtable = TESTexture1024_vftable;
        component += sizeof(TESTexture1024);
    } while (--remaining >= 0);
    this->firstArray.entries = 0;
    this->firstArray.capacity = 0;
    this->secondArray.entries = 0;
    this->secondArray.capacity = 0;
    this->soundList_m_item = 0;
    this->soundList_m_pkNext = 0;
    BSTArrayHeapAllocator_ctor(&this->SkyStaticsA);
    BSTArrayBase_ctor(&this->effectCount);
    component = reinterpret_cast<char*>(ambientColors);
    remaining = 7;
    do
    {
        BGSDirectionalAmbientLightingColors_ctor(reinterpret_cast<BGSDirectionalAmbientLightingColors*>(component));
        component += sizeof(BGSDirectionalAmbientLightingColors);
    } while (--remaining >= 0);
    TESModel_ctor(&this->Aurora);
    this->cFormType = 0x39;
    TESWeather_InitializeData(this);
    return this;
}
}   // namespace ns_TESWeather_ctor

// @f4 0x14048c170  shared/tesforms/world/TESWeather.cpp:126
namespace ns_TESWeather_dtor {
// External helpers used to initialise and tear down this form's subobjects.
void TESWeather_ClearData(void* obj);
void TESModel_dtor(void* obj);
void BSSimpleList_TESWeather_WeatherSound_dtor(void* obj);
void TESTexture_dtor(void* obj);
void TESForm_dtor(void* obj);
void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

// One element of the fixed sky-static table held by a weather form.
struct TESTexture1024 {
    char storage[0x10];
};

// The small array bookkeeping block that follows the heap allocator.
struct WeatherArrayBase {
    uint32_t size;
};

class TESWeather {
public:
    virtual ~TESWeather();

    virtual void unimplementedVirtual();  // src: RTTI (TESWeather vtable)

    char beforeSkyStatics[0x20];                    // 0x008
    TESTexture1024 skyStatics[32];                  // 0x028
    char beforeSubobjects[0xdc8 - 0x228];           // 0x228
    char subobjectdc8[0x10];                        // 0xdc8
    BSTArrayHeapAllocator allocator;                // 0xdd8
    WeatherArrayBase arrayBase;                     // 0xde8
    char beforeFieldF78[0xf78 - 0xdec];             // 0xdec
    char fieldF78[0x10];                            // 0xf78
};

TESWeather::~TESWeather() {
    TESWeather_ClearData(this);
    TESModel_dtor(&this->fieldF78);

    if (this->allocator.data != 0) {
        this->allocator.Deallocate();
        this->arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&this->arrayBase);
    BSTArrayHeapAllocator_dtor(&this->allocator);
    BSSimpleList_TESWeather_WeatherSound_dtor(&this->subobjectdc8);

    char* entry = &this->skyStatics[0].storage[0] + 0x200;
    for (int i = 31; i >= 0; --i) {
        entry -= 0x10;
        TESTexture_dtor(entry);
    }

    TESForm_dtor(this);
}
}   // namespace ns_TESWeather_dtor

// @f4 0x14048c220  shared/tesforms/world/TESWeather.cpp:1153
class TESWeather_GetCloudColor_Class
{
public:
    uint32_t TESWeather_GetCloudColor(uint32_t index, int32_t kind) const;

    uint8_t unknown000[0x268];
    uint32_t values[0x2E2];
    uint32_t count;
};

uint32_t TESWeather_GetCloudColor_Class::TESWeather_GetCloudColor(uint32_t index, int32_t kind) const
{
    uint32_t result;
    if (kind == 1)
        result = 0x9b9b9b;
    else if (kind == 3)
        result = 0x1c140f;
    else
        result = kind == 0 ? 0x5b4b46 : 0x6c5953;

    uint32_t total = count;
    if (total != 0)
    {
        if (index >= total)
            index = 0;
        result = values[(int64_t)kind + (uint64_t)index * 8];
    }
    return result;
}

// @f4 0x14048c280  shared/tesforms/world/TESWeather.cpp:1173
// Reasoned: a table of 32-bit values with 8 columns at 0x268 (row count at 0xdf0); sets one in range.
struct TESWeather_SetCloudColor_Table
{
    void TESWeather_SetCloudColor(uint32_t row, int32_t column, uint32_t value);

    uint8_t  unk000[0x268];
    uint32_t values[1][8]; // 0x268
    uint8_t  pad[0xdf0 - 0x268 - 0x20];
    uint32_t rows;         // 0xdf0
};

void TESWeather_SetCloudColor_Table::TESWeather_SetCloudColor(uint32_t row, int32_t column, uint32_t value)
{
    if (row < rows)
        values[row][column] = value;
}

// @f4 0x14048c2b0  shared/tesforms/world/TESWeather.cpp:1181
namespace ns_TESWeather_GetCloudAlpha {
struct TESWeather
{
    uint8_t unknown000[0x668];
    float values[1];
    uint8_t unknown66c[0x784];
    uint32_t uiNumCloudLayers;
    float GetCloudAlpha(uint32_t index, int32_t offset);
};

extern float real_3f800000;

float TESWeather::GetCloudAlpha(uint32_t auiLayer, int32_t aeColorTime)
{
    uint32_t count = uiNumCloudLayers;
    if (count != 0)
    {
        if (auiLayer >= count)
            auiLayer = 0;
        uint64_t position = (uint64_t)aeColorTime + (uint64_t)auiLayer * 8;
        return values[position];
    }
    return real_3f800000;
}
}   // namespace ns_TESWeather_GetCloudAlpha

// @f4 0x14048d330  shared/tesforms/world/TESWeather.cpp:875
namespace ns_TESWeather_InitItemImpl {
class TESFile;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
  const TESFileArray* sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((flags >> 3) & 1) != 0; }
  void reportMissing() const {
    struct Methods {
      void *operations[0x39];
      unsigned (*editorIDLength)(const TESForm *);
    };
    (*reinterpret_cast<const Methods *const *>(this))->editorIDLength(this);
  }
};
class MagicItem : public TESForm {};
class BGSShaderParticleGeometryData : public TESForm {};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void TESForm_SetInitialized(TESForm *, bool);
struct SpellData {
  MagicItem *pSpell;
  void *conditions;
};
struct WeatherSound {
  BGSSoundDescriptorForm *sound;
  unsigned kind;
};
struct WeatherSoundList {
  WeatherSound *entry;
  WeatherSoundList *next;
};
struct WeatherFormArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESForm **entries() const { return static_cast<TESForm **>(data); }
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : entries(); }
  TESForm **limit(unsigned n) const {
    if (n == 0)
      return 0;
    return entries() + n;
  }
  TESForm **erase(TESForm **pos, unsigned &count) {
    unsigned index = static_cast<unsigned>(pos - entries());
    if (count == 1 && data) {
      size = 0;
      count = 0;
      return 0;
    }
    if (count != 1) {
      MoveItems(data, index, index + 1, count - index - 1, sizeof(TESForm *));
      --size;
    }
    count = size;
    if (!count)
      return 0;
    return entries() + index;
  }
};
class TESWeather : public TESForm {
public:
  virtual void InitItemImpl();
  char weatherData[0xda8 - sizeof(TESForm)];
  SpellData statusEffects[2];
  WeatherSoundList sounds;
  WeatherFormArray skyStatics;
  void *weatherSounds;
  TESImageSpace *imageSpace[8];
  BGSGodRays *godRays[8];
  char skyData[0xfa8 - 0xe78];
  BGSLensFlare *lensFlare;
  void *model;
  BGSShaderParticleGeometryData *precipitation;
  BGSReferenceEffect *referenceEffect;
};
struct FormVisitor {
  TESWeather *owner;
  FormVisitor(TESWeather *w) : owner(w) {}
};
extern void BSTArray_ForEach_SkyStaticFunctors(WeatherFormArray *, const FormVisitor &);
template <class T> unsigned storedID(T *ptr) {
  return static_cast<unsigned>(reinterpret_cast<size_t>(ptr));
}
template <class T>
void link(T *&ptr, TESWeather *weather, unsigned &id, bool report,
          bool storeFirst) {
  id = storedID(ptr);
  if (id) {
    TESForm::AddCompileIndex(id, weather->GetFile(-1));
    T *value = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
    if (storeFirst)
      ptr = value;
    if (report && !value)
      weather->reportMissing();
    if (!storeFirst)
      ptr = value;
  }
}
// src: RTTI TESWeather and the public TESForm virtual interface
void TESWeather::InitItemImpl() {
  if (this->initialized())
    return;
  for (unsigned i = 0; i < 8; ++i) {
    unsigned tempint;
    link(this->imageSpace[i], this, tempint, true, false);
    link(this->godRays[i], this, tempint, true, true);
  }
  unsigned tempint = storedID(this->precipitation);
  if (tempint) {
    TESForm::AddCompileIndex(tempint, this->GetFile(-1));
    TESForm *base = TESForm_GetFormByNumericID(tempint);
    BGSShaderParticleGeometryData *data =
        base && base->formType == 0x3b
            ? static_cast<BGSShaderParticleGeometryData *>(TESForm_GetFormByNumericID(tempint))
            : 0;
    if (!data)
      this->reportMissing();
    this->precipitation = data;
  }
  link(this->referenceEffect, this, tempint, true, true);
  BSTArray_ForEach_SkyStaticFunctors(&this->skyStatics, FormVisitor(this));
  WeatherFormArray &arr = this->skyStatics;
  unsigned count = arr.size;
  TESForm **p = arr.begin();
  while (p != arr.limit(count)) {
    if (!*p)
      p = arr.erase(p, count);
    else
      ++p;
  }
  link(this->lensFlare, this, tempint, true, true);
  for (WeatherSoundList *p = &this->sounds; p && p->entry; p = p->next)
    link(p->entry->sound, this, tempint, false, true);
  for (unsigned i = 0; i < 2; ++i)
    link(this->statusEffects[i].pSpell, this, tempint, false, true);
  TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESWeather_InitItemImpl

// @f4 0x14048d700  shared/tesforms/world/TESWeather.cpp:992
namespace ns_TESWeather_InitializeData {
struct TESImageSpace;
struct BGSGodRays;
struct BGSLensFlare;
struct BGSShaderParticleGeometryData;
struct BGSReferenceEffect;

struct WeatherFog {
    float dayNear, dayFar, nightNear, nightFar;
    float dayPower, nightPower, dayMax, nightMax;
    float dayHeightMid, dayHeightRange, nightHeightMid, nightHeightRange;
    float dayDensityScale, nightDensityScale;
    float dayFarHeightMid, dayFarHeightRange, nightFarHeightMid, nightFarHeightRange;
};


enum WeatherColor { waterMultiplier = 14, sunGlare, moonGlare };

struct TESWeather : TESForm {
    unsigned spellContext;
    struct CloudTexture { void* type; const char* path; };
    CloudTexture cloudTexture[32];
    signed char cloudLayerSpeedY[32], cloudLayerSpeedX[32];
    unsigned cloudColorData[32][8];
    float cloudAlpha[32][8];
    unsigned cloudLayerDisabledBits;
    unsigned char weatherData[20];
    WeatherFog fog;
    unsigned colorData[19][8];
    float fogColorScales[4][8];
    unsigned char weatherSpellData[0x20], soundList[0x10], skyStatics[0x18];
    unsigned numCloudLayers;
    TESImageSpace* imageSpace[8];
    BGSGodRays* godRays[8];
    unsigned char directionalAmbientLightingColors[8][0x20];
    unsigned char auroraModel[0x30];
    BGSLensFlare* sunGlareLensFlare;
    float volatilityMult, visibilityMult;
    BGSShaderParticleGeometryData* precipitationData;
    BGSReferenceEffect* referenceEffect;

    void InitializeData() override;
};

// src: RTTI TESWeather and the modding community TESForm virtual layout
void TESWeather::InitializeData() {
    numCloudLayers = 3;
    memset(colorData, 0, sizeof(colorData));
    memset(weatherData, 0, sizeof(weatherData));
    std::fill_n(reinterpret_cast<unsigned char*>(&fog), sizeof(fog), static_cast<unsigned char>(0));
    fog.dayPower = 1.0f;
    fog.nightPower = 1.0f;
    fog.dayMax = 1.0f;
    fog.nightMax = 1.0f;
    fog.dayHeightRange = 10000.0f;
    fog.nightHeightRange = 10000.0f;
    fog.dayDensityScale = 1.0f;
    fog.nightDensityScale = 1.0f;
    memset(cloudLayerSpeedY, 127, sizeof(cloudLayerSpeedY));
    memset(cloudLayerSpeedX, 127, sizeof(cloudLayerSpeedX));
    memset(cloudColorData, 0, sizeof(cloudColorData));
    for (unsigned layer = 0; layer < 32; ++layer)
        for (unsigned time = 0; time < 8; ++time)
            cloudAlpha[layer][time] = 1.0f;
    memset(imageSpace, 0, sizeof(imageSpace));
    memset(godRays, 0, sizeof(godRays));
    precipitationData = 0;
    referenceEffect = 0;
    cloudLayerDisabledBits = 0;
    for (unsigned time = 0; time < 8; ++time) {
        colorData[waterMultiplier][time] = 0x00ffffff;
        colorData[moonGlare][time] = 0x00ffffff;
        colorData[sunGlare][time] = 0x00ffffff;
    }
    for (unsigned channel = 0; channel < 4; ++channel)
        for (unsigned time = 0; time < 8; ++time)
            fogColorScales[channel][time] = 1.0f;
    sunGlareLensFlare = 0;
    volatilityMult = 1.0f;
    visibilityMult = 1.0f;
}
}   // namespace ns_TESWeather_InitializeData

// @f4 0x14048d960  shared/tesforms/world/TESWeather.cpp:1042
namespace ns_TESWeather_ClearData {
// A form component: only the slot this function calls is named.
class TESModel {
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

// A texture component, 16 bytes.
class TESTexture1024 : public TESModel {
public:
    void* TextureName;
};

// The sky statics array: heap block followed by the element count.
class StaticArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};


// src: RTTI
class TESWeather : public TESForm {
public:
    // The weather's sound list.
    class WeatherSoundList {
    public:
        void FlushList();

        void* entries[2];
    };

    virtual void ClearData();

    uint32_t eContext;
    TESTexture1024 cloudTexture[32];
    uint8_t unk228[0xdc8 - 0x228];
    WeatherSoundList soundList;
    StaticArray skyStatics;
    uint8_t unkDF0[0xf78 - 0xdf0];
    TESModel aurora;
};

// src: PC_PDB_2019 0x14048d960
void TESWeather::ClearData()
{
    TESForm::ClearData();
    soundList.FlushList();
    skyStatics.Clear();
    aurora.ClearDataComponent();
    for (int i = 0; i < 32; i++) {
        cloudTexture[i].ClearDataComponent();
    }
}
}   // namespace ns_TESWeather_ClearData

// @f4 0x14048d9f0  shared/tesforms/world/TESWeather.cpp:1053
namespace ns_TESWeather_MakeDefault {
struct FormHeader {
    void* vtable;
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    unsigned short changeFlags;
    unsigned char type;
};

struct TESTexture1024 { void* vtable; FixedString name; };
struct SpellData { void* spell; float threshold; };
struct WeatherSoundList { void* sound; void* next; };
struct StaticStorage { void** data; unsigned capacity; };
struct SkyStatics { StaticStorage storage; unsigned size; };

enum TimeOfDay { sunrise, day, sunset, night, earlySunrise, lateSunrise, earlySunset, lateSunset };
enum WeatherProperty {
    windSpeed, cloudSpeedY, cloudSpeedX, transition, sunGlare, sunDamage, beginPrecip, endPrecip,
    beginThunder, endThunder, thunderFrequency, weatherFlags, lightningR, lightningG, lightningB,
    beginEffect, endEffect, windDirection, windRange, windTurbulence
};
struct TESWeather {
    FormHeader form;
    unsigned spellContext;
    TESTexture1024 cloudTexture[32];
    unsigned char cloudLayerSpeedY[32];
    unsigned char cloudLayerSpeedX[32];
    unsigned cloudColor[32][8];
    float cloudAlpha[32][8];
    unsigned disabledClouds;
    unsigned char weatherData[20];
    float fog[18];
    unsigned color[19][8];
    float fogColorScales[4][8];
    SpellData weatherSpells[2];
    WeatherSoundList sounds;
    SkyStatics skyStatics;
    unsigned numCloudLayers;
    void* imageSpace[8];
    void* godRays[8];
    BGSDirectionalAmbientLightingColors ambient[8];
    TESModel aurora;
    BGSLensFlare* lensFlare;
    float volatility;
    float visibility;
    void MakeDefault();
};

extern __declspec(thread) unsigned etMemContextS;
extern FixedString& BSFixedString_operator_shl(FixedString* name, const char* value);

void TESWeather::MakeDefault()
{
    numCloudLayers = 3;
    unsigned previousContext = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_operator_shl(&cloudTexture[0].name, "Sky\\WastelandCloudCloudyUpper01.dds");
    etMemContextS = 0x62;
    BSFixedString_operator_shl(&cloudTexture[1].name, "Sky\\WastelandCloudHorizon01.dds");
    etMemContextS = 0x62;
    BSFixedString_operator_shl(&cloudTexture[2].name, "Sky\\WastelandCloudCloudyLower01.dds");
    etMemContextS = previousContext;

    cloudLayerSpeedY[0] = 51;
    cloudLayerSpeedX[0] = 51;
    cloudColor[0][sunrise] = 0x5B4B46;
    cloudColor[0][day] = 0x9B9B9B;
    cloudColor[0][sunset] = 0x6C5953;
    cloudColor[0][night] = 0x1C140F;
    cloudColor[0][earlySunrise] = 0x3B2F2A;
    cloudColor[0][lateSunrise] = 0x7B7370;
    cloudColor[0][earlySunset] = 0x837A77;
    cloudColor[0][lateSunset] = 0x443631;
    weatherData[windSpeed] = 51;
    weatherData[transition] = 255;
    weatherData[sunGlare] = 255;
    weatherData[sunDamage] = 255;
    weatherData[beginPrecip] = 0;
    weatherData[endPrecip] = 255;
    weatherData[beginThunder] = 0;
    weatherData[endThunder] = 255;
    weatherData[thunderFrequency] = 50;
    weatherData[weatherFlags] = 0;
    weatherData[windDirection] = 0;
    weatherData[windRange] = 0;
    weatherData[windTurbulence] = 51;

    fog[0] = fog[2] = 27852.8f;
    fog[1] = fog[3] = 163840.0f;
    fog[8] = fog[10] = 0.0f;
    fog[9] = fog[11] = 10000.0f;
    fog[14] = fog[16] = 0.0f;
    fog[15] = fog[17] = 10000.0f;
    fog[4] = fog[5] = 1.0f;
    fog[6] = fog[7] = 1.0f;
    fog[12] = fog[13] = 1.0f;

    color[7][sunrise] = 0x846C66;
    color[0][sunrise] = 0x846C66;
    color[7][day] = 0x71533E;
    color[0][day] = 0x71533E;
    color[7][sunset] = 0x846D66;
    color[0][sunset] = 0x846D66;
    color[7][night] = 0x100A05;
    color[0][night] = 0x100A05;
    color[8][sunrise] = 0x5F6DB6;
    color[1][sunrise] = 0x5F6DB6;
    color[12][sunrise] = 0x5F6DB6;
    color[17][sunrise] = 0x5F6DB6;
    color[18][sunrise] = 0x5F6DB6;
    color[8][day] = 0xD19A83;
    color[1][day] = 0xD19A83;
    color[12][day] = 0xD19A83;
    color[17][day] = 0xD19A83;
    color[18][day] = 0xD19A83;
    color[8][sunset] = 0x5782A8;
    color[1][sunset] = 0x5782A8;
    color[12][sunset] = 0x5782A8;
    color[17][sunset] = 0x5782A8;
    color[18][sunset] = 0x5782A8;
    color[8][night] = 0x261B0F;
    color[1][night] = 0x261B0F;
    color[12][night] = 0x261B0F;
    color[17][night] = 0x261B0F;
    color[18][night] = 0x261B0F;
    color[3][sunrise] = 0x252212;
    color[3][day] = 0x857065;
    color[3][sunset] = 0x35221A;
    color[3][night] = 0x281C15;
    color[4][sunrise] = 0x79A5FF;
    color[4][day] = 0xCAEDFF;
    color[4][sunset] = 0x499AE2;
    color[4][night] = 0x764D34;
    color[5][sunrise] = 0x779FF2;
    color[5][day] = 0xBED9DE;
    color[5][sunset] = 0x9DBDFF;
    color[5][night] = 0x000000;
    color[14][sunrise] = 0xFFFFFF;
    color[14][day] = 0xFFFFFF;
    color[14][sunset] = 0xFFFFFF;
    color[14][night] = 0xFFFFFF;
    color[16][sunrise] = 0xFFFFFF;
    color[16][day] = 0xFFFFFF;
    color[16][sunset] = 0xFFFFFF;
    color[16][night] = 0xFFFFFF;
    color[15][sunrise] = 0xFFFFFF;
    color[15][day] = 0xFFFFFF;
    color[15][sunset] = 0xFFFFFF;
    color[15][night] = 0xFFFFFF;
    volatility = 1.0f;
    visibility = 1.0f;
}
}   // namespace ns_TESWeather_MakeDefault

// @f4 0x14048dde0  shared/tesforms/world/TESWeather.cpp:395
// src: the weather loader interpolates two time-of-day color slots in each row.
void BlendWeatherColorRows(uint32_t* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride) {
        row[destination] = 0;
        uint32_t shift = 24;
        for (uint32_t mask = 0xff000000; mask; mask >>= 8, shift -= 8) {
            row[destination] <<= 8;
            row[destination] |= (((row[first] & mask) >> shift) + ((row[second] & mask) >> shift)) >> 1;
        }
    }
}

// @f4 0x14048dec0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeather_lambda_b5eec0c4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeather_lambda_b5eec0c4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeather_lambda_b5eec0c4_operator_call

// @f4 0x14048df40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeather_lambda_ab346025_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeather_lambda_ab346025_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeather_lambda_ab346025_operator_call

// @f4 0x14048dfd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeather_lambda_1a8c0bd2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESWeather_lambda_1a8c0bd2_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWeather_lambda_1a8c0bd2_operator_call

// @f4 0x14048dff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeather_lambda_1a8c0bd2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESWeather_lambda_1a8c0bd2_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWeather_lambda_1a8c0bd2_helper_func_cdecl

// @f4 0x14048e020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeather_lambda_217fefff_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESWeather_lambda_217fefff_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESWeather_lambda_217fefff_operator_call

// @f4 0x14048e070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeather_lambda_217fefff_helper_func_cdecl {
struct Record
{
    void* vtable;
    uint32_t references;
    volatile uint32_t state;
};

struct RecordQueue;

struct RecordManager
{
    RecordQueue& DeferredQueue()
    {
        return *reinterpret_cast<RecordQueue*>(reinterpret_cast<char*>(this) + 0x100);
    }
};

extern RecordManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(RecordQueue* queue, Record* record);

bool TESWeather_lambda_217fefff_helper_func_cdecl(Record* const& aHandle)
{
    RecordManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Record* record = aHandle;
    const uint32_t state = record->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->DeferredQueue(), record);
        (void)record->state;
    }
    return true;
}
}   // namespace ns_TESWeather_lambda_217fefff_helper_func_cdecl

// @f4 0x14048e170  shared/tesforms/world/TESWeather.cpp:386
// src: the weather loader fills intermediate time-of-day slots in cloud alpha rows.
void BlendWeatherAlphaRows(float* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride)
        row[destination] = (row[first] + row[second]) * 0.5f;
}

// @f4 0x14048e270  bscore/BSTArray.h:676
#pragma push_macro("LocalTESForm")
#pragma push_macro("LocalTESObjectSTAT")
namespace ns_BSTArray_ForEach_SkyStaticFunctors {
// addr: 0x14048e270
// src: public symbol name, PC_PDB_2019 0x14048e270
// BSTArray<TESObjectSTAT*,BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>:
// resolves each stored form id to its static and flags it as a sky object.

#define LocalTESForm TESForm
#define LocalTESObjectSTAT TESObjectSTAT

class TESFile;

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}

class TESForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void SetAltered();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class LocalTESObjectSTAT : public TESForm
{
public:
    void SetIsSkyObject(bool abSky);
};

namespace SkyStaticFunctors {
struct LocalInitSkyStaticFunctor
{
    TESForm* pOwner;

    __forceinline BSContainer::ForEachResult operator()(LocalTESObjectSTAT*& arpStatic) const
    {
        TESForm* pForm = pOwner;
        unsigned int uiFormID = (unsigned int)(unsigned __int64)arpStatic;
        if (uiFormID && pForm)
        {
            TESForm::AddCompileIndex(uiFormID, pForm->GetFile(-1));
            arpStatic = dynamic_cast<LocalTESObjectSTAT*>(TESForm::GetFormByNumericID(uiFormID));
            if (!arpStatic)
            {
                pOwner->SetAltered();
                return BSContainer::Continue;
            }
        }
        arpStatic->SetIsSkyObject(true);
        return BSContainer::Continue;
    }
};
}

struct StaticArray
{
    LocalTESObjectSTAT** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator
    {
    public:
        explicit iterator(LocalTESObjectSTAT** apCurrent = 0) : pCurrent(apCurrent) {}
        LocalTESObjectSTAT*& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        LocalTESObjectSTAT** pCurrent;
    };

    iterator begin()
    {
        if (!uiSize)
            return iterator();
        return iterator(pData);
    }

    iterator end()
    {
        return iterator(!uiSize ? 0 : pData + uiSize);
    }

    BSContainer::ForEachResult BSTArray_ForEach_SkyStaticFunctors(SkyStaticFunctors::LocalInitSkyStaticFunctor& arFunctor);
};

BSContainer::ForEachResult StaticArray::BSTArray_ForEach_SkyStaticFunctors(
    SkyStaticFunctors::LocalInitSkyStaticFunctor& functor)
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (functor(*iter) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_SkyStaticFunctors
#pragma pop_macro("LocalTESForm")
#pragma pop_macro("LocalTESObjectSTAT")

// @f4 0x14048e350  shared/fileio/TESFile.h:665
namespace ns_TESFile_GetChunkDataStructArrayStream_TESWeather_SpellData {
struct TESFile;

struct TESFile
{
    uint8_t pad0[0x2b0];
    unsigned short m_currentform_sFormVersion; // +0x2b0
    uint8_t pad2b2[0x6];
    int m_actualChunkSize; // +0x2b8
    int GetChunkDataStructArrayStream(void* apArg2, int apArg3);
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char TESFile_GetChunkData_uint(TESFile*, void*, int);
void* TESWeather_SpellData_LoadFrom(void*, void*);
void* BSStreamer_ScrapAllocator_Allocate(void*, void*, int);
void* BSStreamer_ScrapAllocator_Free(void*);

int TESFile::GetChunkDataStructArrayStream(void* apData, int auiCount)
{
    StackObj20 streamer;
    streamer.m8 = m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&streamer, apData, auiCount);
    int value2 = m_currentform_sFormVersion;
    int value3 = m_actualChunkSize;
    streamer.m10 = streamer.m0;
    streamer.m18 = value2;
    unsigned char result2 = TESFile_GetChunkData_uint(this, streamer.m0, value3);
    void* value8 = apData;
    if (result2 != 0 && auiCount != 0)
    {
        void* cur = apData;
        unsigned __int64 cur2 = (unsigned int)auiCount;
        do
        {
            TESWeather_SpellData_LoadFrom(cur, &streamer);
            cur = (uint8_t*)cur + 0x10;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value8 = cur;
    }
    BSStreamer_ScrapAllocator_Free(&streamer);
    return result2;
}
}   // namespace ns_TESFile_GetChunkDataStructArrayStream_TESWeather_SpellData

// @f4 0x14048e5b0  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_TESObjectSTAT {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870


// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_TESObjectSTAT(MaterialSwapArray& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace ns_RemoveAllEqual_TESObjectSTAT

// @f4 0x14048e690  shared/tesforms/world/TESWeather.cpp:370
// Copies count packed 32-bit values into rows of width values, stepping stride values between row starts.
void ShuffleData_unsigned_int(const uint32_t* source, uint32_t count, uint32_t* destination, uint32_t width, uint32_t stride)
{
    const uint32_t* end = source + count;
    while (source != end)
    {
        uint32_t* row = destination;
        for (uint32_t x = 0; x < width; ++x)
            row[x] = *source++;
        destination += stride;
    }
}

// @f4 0x14048e6e0  shared/tesforms/world/TESWeather.cpp:370
// src: the weather loader expands compact cloud alpha rows to their in-memory stride.
void ExpandWeatherAlphaRows(const float* source, uint32_t count, float* row,
                            uint32_t width, uint32_t stride) {
    const float* end = source + count;
    while (source != end) {
        for (uint32_t i = 0; i < width; ++i)
            row[i] = *source++;
        row += stride;
    }
}

// @f4 0x14048e7e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_ctor

// @f4 0x14048e840  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESWeather_57_ctor {
class TESWeather;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWeather, 57>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(57, this);
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_ctor

// @f4 0x14048e8b0  bsshader/ImageSpaceData.h:181
namespace ns_ImageSpaceLUTData_ctor {
struct BSFixedString
{
    void* pData;
    BSFixedString() throw();
};

struct ImageSpaceLUTData
{
    BSFixedString names[4];
    uint32_t ints[4];
    void* a[4];
    void* b[4];

    ImageSpaceLUTData() throw();
};

BSFixedString* BSFixedString_ctor(BSFixedString* s) throw();

BSFixedString::BSFixedString() throw() { BSFixedString_ctor(this); }

ImageSpaceLUTData* ImageSpaceLUTData_ctor(ImageSpaceLUTData* self)
{
    BSFixedString* n = self->names;
    int i = 3;
    do { BSFixedString_ctor(n); ++n; } while (--i >= 0);
    self->a[0] = 0;
    self->a[1] = 0;
    self->a[2] = 0;
    self->a[3] = 0;
    for (int i = 0; i < 4; ++i)
    {
        self->ints[i] = 0;
        self->b[i] = 0;
    }
    return self;
}
}   // namespace ns_ImageSpaceLUTData_ctor

// @f4 0x14048e950
namespace ns_TESTexture1024_ctor {
extern char TESTexture1024_vftable;

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESTexture1024_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &TESTexture1024_vftable;
    return object;
}
}   // namespace ns_TESTexture1024_ctor

// @f4 0x14048e9a0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESWeather_WeatherSound_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESWeather_WeatherSound_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESWeather_WeatherSound_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESWeather_WeatherSound_dtor

// @f4 0x14048ea40  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_dtor {
struct TESObjectSTAT;  // TESObjectSTAT
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectSTATPtrArray::BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_dtor

// @f4 0x14048eaa0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESWeather_57_dtor {
class TESWeather;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(57);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_dtor

// @f4 0x14048ebe0  shared/tesforms/world/TESWeather.cpp:87
namespace ns_SkyStaticFunctors_InitSkyStaticFunctor_operator_call {
// addr: 0x14048ebe0
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESObjectSTAT_RTTI_Type_Descriptor[];

struct FormVtbl {
    uint8_t unk00[0x1c8];
    void (*slot1c8)(void* self);
};

struct FormObj {
    FormVtbl* vtbl;
};

struct FormHolder {
    FormObj* form;
};

union FormSlot {
    uint32_t formId;
    void* object;
};

void* TESForm_GetFile(void* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, void* file);
void* TESForm_GetFormByNumericID(uint32_t formId);
void TESObjectSTAT_SetIsSkyObject(void* object, uint8_t flag);

int SkyStaticFunctors_InitSkyStaticFunctor_operator_call(FormHolder* holder, FormSlot* apSkyStatic)
{
    uint32_t formId = apSkyStatic->formId;
    FormObj* form = holder->form;
    if (formId != 0 && form != 0) {
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&formId, file);
        void* rec = TESForm_GetFormByNumericID(formId);
        apSkyStatic->object = __RTDynamicCast(rec, 0, TESForm_RTTI_Type_Descriptor, TESObjectSTAT_RTTI_Type_Descriptor, 0);
        if (apSkyStatic->object == 0) {
            holder->form->vtbl->slot1c8(holder->form);
            return BSContainer::Continue;
        }
    }
    TESObjectSTAT_SetIsSkyObject(apSkyStatic->object, 1);
    return BSContainer::Continue;
}
}   // namespace ns_SkyStaticFunctors_InitSkyStaticFunctor_operator_call

// @f4 0x14048ec80
namespace ns_BSSimpleList_TESWeather_WeatherSound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESWeather_WeatherSound_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESWeather_WeatherSound_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESWeather_WeatherSound_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESWeather_WeatherSound_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESWeather_WeatherSound_scalar_deleting_dtor

// @f4 0x14048ece0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESWeather_57_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWeather, 57>* ConcreteFormFactory_TESWeather_57_scalar_deleting_dtor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048ed50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWeather, 57>* ConcreteObjectFormFactory_TESWeather_57_55_7_scalar_deleting_dtor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048edc0
namespace ns_TESTexture1024_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTexture1024_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESTexture1024_scalar_deleting_dtor

// @f4 0x14048ee20
namespace ns_TESWeather_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWeather_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWeather_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWeather_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWeather_scalar_deleting_dtor

// @f4 0x14048ee80  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x14048eee0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESWeather_WeatherSound_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_TESWeather_WeatherSound_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESWeather_WeatherSound_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_TESWeather_WeatherSound_AddTail

// @f4 0x14048efb0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x14048eff0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_Clear {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectSTATPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_Clear

// @f4 0x14048f030  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESWeather_57_Create {
class MemoryManager;
class TESWeather;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWeather* TESWeather_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWeather* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWeather* ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xfc8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESWeather_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_Create

// @f4 0x14048f090  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESWeather_57_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWeatherFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x39);
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_GetFormID

// @f4 0x14048f0a0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESWeather_57_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESWeather_57_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESWeather_57_GetFormName

// @f4 0x14048f0b0  bscore/BSTArray.inl:865
int64_t BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x14048f0c0  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_TESWeather_WeatherSound_GetItem(void* self) { return self; }

// @f4 0x14048f0d0  shared/formcomponents/TESTexture1024.h:27
class TESTexture1024;

unsigned int TESTexture1024_GetMaxAllowedSize(const TESTexture1024*)
{
    return 0x400u;
}

// @f4 0x14048f0e0  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_TESWeather_WeatherSound_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_TESWeather_WeatherSound_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_TESWeather_WeatherSound_GetNext

// @f4 0x14048f0f0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWeatherFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectCategory

// @f4 0x14048f100  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectName

// @f4 0x14048f110  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWeatherFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x37);
}
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_GetObjectType

// @f4 0x14048f120  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_MoveItems {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectSTATPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESObjectSTAT*));
}
}   // namespace ns_BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_MoveItems

// @f4 0x14048f150  bscore/BSTArray.inl:1040
void BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14048f1b0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESWeather_WeatherSound_RemoveAll {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    typedef void (*NodeDisposer)(ListNode* node, void* context);

    void* value;
    ListNode* next;

    void BSSimpleList_TESWeather_WeatherSound_RemoveAll(NodeDisposer dispose, void* context);
};

void ListNode::BSSimpleList_TESWeather_WeatherSound_RemoveAll(NodeDisposer apDeallocateFn, void* apArg)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(next, apArg);
        else
        {
            ListNode* detached = next;
            if (detached)
            {
                detached->BSSimpleList_TESWeather_WeatherSound_RemoveAll(0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, detached, false);
            }
        }
        next = following;
    }
    value = 0;
}
}   // namespace ns_BSSimpleList_TESWeather_WeatherSound_RemoveAll

// @f4 0x14048f280  bscore/BSTArray.inl:1076
struct ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry** position;

    explicit EntryIterator(ArrayEntry** position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_TESObjectSTAT_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    if (count == 1)
    {
        if (entries)
        {
            count = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
        --count;
    }
    if (count == 0)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}

// @f4 0x1429ce960  shared/tesforms/world/TESWeather.cpp:63
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char TESWeather_kImageSpaceBaseData[];
void ImageSpaceBaseData_ctor(void*);

void init_TESWeather_kImageSpaceBaseData()
{
    ImageSpaceBaseData_ctor(TESWeather_kImageSpaceBaseData);
}

// @f4 0x1429ce970  shared/tesforms/world/TESWeather.cpp:64
namespace ns_init_TESWeather_kImageSpaceLUTData {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSGraphics
{
    struct Texture;
}

struct ImageSpaceLUTData
{
    enum
    {
        MAX_TEXTURES = 4
    };

    BSFixedString pFilenameA[MAX_TEXTURES];
    float fWeightA[MAX_TEXTURES];
    NiPointer<NiTexture> spTextureA[MAX_TEXTURES];
    BSGraphics::Texture* pTextureA[MAX_TEXTURES];
};

// The static itself: 16-byte aligned because it is a 112-byte global object.
__declspec(align(16)) extern uint8_t TESWeather_kImageSpaceLUTData[];

void BSFixedString_ctor(BSFixedString* str);
void atexit_TESWeather_kImageSpaceLUTData();

// src: PC_PDB_2019 0x1429ce970
void init_TESWeather_kImageSpaceLUTData()
{
    BSFixedString* pFilename = (BSFixedString*)TESWeather_kImageSpaceLUTData;
    for (int i = 3; i >= 0; i--)
        BSFixedString_ctor(pFilename++);

    ImageSpaceLUTData* p = (ImageSpaceLUTData*)TESWeather_kImageSpaceLUTData;

    for (unsigned int i = 0; i < 4; i++)
        p->spTextureA[i].m_pObject = 0;

    for (unsigned int i = 0; i < 4; i++)
    {
        p->fWeightA[i] = 0.0f;
        p->pTextureA[i] = 0;
    }

    atexit(atexit_TESWeather_kImageSpaceLUTData);
}
}   // namespace ns_init_TESWeather_kImageSpaceLUTData

// @f4 0x1429ce9f0  shared/tesforms/world/TESWeather.cpp:46
namespace ns_init_sWeatherFactory {
extern void* sWeatherFactory;
extern void* ConcreteObjectFormFactory_TESWeather_57_55_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sWeatherFactory();
int atexit_atonexit(void (*apFunc)());

void init_sWeatherFactory()
{
	IFormFactory_RegisterFormFactory(0x39, &sWeatherFactory);
	sWeatherFactory = ConcreteObjectFormFactory_TESWeather_57_55_7_vftable;
	atexit_atonexit(atexit_sWeatherFactory);
}
}   // namespace ns_init_sWeatherFactory

// @f4 0x142b6ad10
namespace ns_atexit_TESWeather_kImageSpaceLUTData {
class NiRefObject
{
public:
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct FixedStringHandle
{
    uint64_t unk00;
};

void BSFixedString_dtor(FixedStringHandle* str);

extern NiRefObject* TESWeather_kImageSpaceLUTData_pTextureA_0;
extern FixedStringHandle TESWeather_kImageSpaceLUTData_fWeightA_0;

void atexit_TESWeather_kImageSpaceLUTData()
{
    int total = 3;
    int index = total;
    NiRefObject** handle = &TESWeather_kImageSpaceLUTData_pTextureA_0;
    do
    {
        --handle;
        NiRefObject* object = *handle;
        if (object != 0)
        {
            long count0 = _InterlockedDecrement(&object->m_uiRefCount);
            if (count0 == 0)
                object->DeleteThis();
        }
        --index;
    } while (index >= 0);

    FixedStringHandle* string = &TESWeather_kImageSpaceLUTData_fWeightA_0;
    do
    {
        --string;
        BSFixedString_dtor(string);
        --total;
    } while (total >= 0);
}
}   // namespace ns_atexit_TESWeather_kImageSpaceLUTData

// @f4 0x142b6ad80
namespace ns_atexit_sWeatherFactory {
extern const unsigned char ConcreteFormFactory_TESWeather_57_vftable[];
extern unsigned __int64 sWeatherFactory;

__int64 IFormFactory_dtor(__int64);  // IFormFactory::~IFormFactory
void IFormFactory_UnregisterFormFactory(char);  // IFormFactory::UnregisterFormFactory

// Dynamic atexit destructor for the file-static TESWeather form factory
// (sWeatherFactory) // src: PDB 1.10.155: restores the base IFormFactory
// vtable, unregisters the factory by its id (57), and destroys it.
void atexit_sWeatherFactory()
{
	sWeatherFactory = (unsigned __int64)ConcreteFormFactory_TESWeather_57_vftable;
	IFormFactory_UnregisterFormFactory('\x39');
	IFormFactory_dtor((__int64)&sWeatherFactory);
}
}   // namespace ns_atexit_sWeatherFactory
