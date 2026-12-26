// src/f4staging/f4blk_141290000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141298030
namespace f4m_141298030 {
struct Scene;
struct MenuInterface;
struct SceneNode;

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct NiColor {
    float red, green, blue;
    NiColor(float r, float g, float b) : red(r), green(g), blue(b) {}
};

extern bool DAT_145adbe10;
extern MenuInterface* DAT_145a5f890;
extern SceneNode* DAT_145adbe38;
extern NiPoint3 DAT_145c08da0;  // Common target for all three spotlights.

Scene* FUN_1409e5b00(MenuInterface* menus);
void FUN_140ae60d0(Scene* scene, NiPoint3 position, NiPoint3 target, SceneNode* parent,
                   float fieldOfView, NiColor diffuse, float radius, float dimmer, bool enabled);

extern float DAT_143808420;  // fLoadingMenuSceneLightX
extern float DAT_143808438;  // fLoadingMenuSceneLightY
extern float DAT_143808450;  // fLoadingMenuSceneLightZ
extern float DAT_143808468;  // fLoadingMenuSceneLightDiffuseColorR
extern float DAT_143808480;  // fLoadingMenuSceneLightDiffuseColorG
extern float DAT_143808498;  // fLoadingMenuSceneLightDiffuseColorB
extern float DAT_1438084b0;  // fLoadingMenuSceneLightRadius
extern float DAT_1438084c8;  // fLoadingMenuSceneLightDimmerValue
extern float DAT_1438084e0;  // fLoadingMenuSceneLightSpotFOV
extern float DAT_1438084f8;  // fLoadingMenuSceneLight2X
extern float DAT_143808510;  // fLoadingMenuSceneLight2Y
extern float DAT_143808528;  // fLoadingMenuSceneLight2Z
extern float DAT_143808540;  // fLoadingMenuSceneLight2DiffuseColorR
extern float DAT_143808558;  // fLoadingMenuSceneLight2DiffuseColorG
extern float DAT_143808570;  // fLoadingMenuSceneLight2DiffuseColorB
extern float DAT_1438085a0;  // fLoadingMenuSceneLight2DimmerValue
extern float DAT_1438085b8;  // fLoadingMenuSceneLight2SpotFOV
extern float DAT_1438085d0;  // fLoadingMenuSceneLight3X
extern float DAT_1438085e8;  // fLoadingMenuSceneLight3Y
extern float DAT_143808600;  // fLoadingMenuSceneLight3Z
extern float DAT_143808618;  // fLoadingMenuSceneLight3DiffuseColorR
extern float DAT_143808630;  // fLoadingMenuSceneLight3DiffuseColorG
extern float DAT_143808648;  // fLoadingMenuSceneLight3DiffuseColorB
extern float DAT_143808678;  // fLoadingMenuSceneLight3DimmerValue
extern float DAT_143808690;  // fLoadingMenuSceneLight3SpotFOV

// src: fLoadingMenuSceneLight settings supply the position and diffuse color for each of three lights.
// All three lights use the first light radius setting.
void ConfigureLoadingMenuLights()
{
    if (!DAT_145adbe10)
        return;

    FUN_140ae60d0(FUN_1409e5b00(DAT_145a5f890),
                  NiPoint3(DAT_143808420, DAT_143808438, DAT_143808450),
                  DAT_145c08da0, DAT_145adbe38,
                  DAT_1438084e0, NiColor(DAT_143808468, DAT_143808480, DAT_143808498),
                  DAT_1438084b0, DAT_1438084c8, true);
    FUN_140ae60d0(FUN_1409e5b00(DAT_145a5f890),
                  NiPoint3(DAT_1438084f8, DAT_143808510, DAT_143808528),
                  DAT_145c08da0, DAT_145adbe38,
                  DAT_1438085b8, NiColor(DAT_143808540, DAT_143808558, DAT_143808570),
                  DAT_1438084b0, DAT_1438085a0, true);
    FUN_140ae60d0(FUN_1409e5b00(DAT_145a5f890),
                  NiPoint3(DAT_1438085d0, DAT_1438085e8, DAT_143808600),
                  DAT_145c08da0, DAT_145adbe38,
                  DAT_143808690, NiColor(DAT_143808618, DAT_143808630, DAT_143808648),
                  DAT_1438084b0, DAT_143808678, true);
}
}   // namespace f4m_141298030

// @f4 0x1412982d0
namespace f4m_1412982d0 {
class BSSoundHandle {
public:
    uint64_t handle;
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle& handle, const char* name, float volume, unsigned int flags,
                              BSISoundDescriptor::ExtraResolutionData* extra);
};

extern "C" BSAudioManager* FUN_141ac9a70();

class LoadingMenu {
protected:
    void InitializeSounds();
};

// src: PC_PDB_2019 0x1412982d0
void LoadingMenu::InitializeSounds() {
    BSSoundHandle* rotationLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x238);
    BSSoundHandle* zoomLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x240);
    FUN_141ac9a70()->GetSoundHandleByName(*rotationLoop, "UILoadScreenRotateHorizontalLP", 0.0f, 0, nullptr);
    FUN_141ac9a70()->GetSoundHandleByName(*zoomLoop, "UILoadScreenZoomLP", 0.0f, 0, nullptr);
}
}   // namespace f4m_1412982d0

// @f4 0x141298350
namespace f4m_141298350 {
extern uint32_t DAT_143808330;
extern uint8_t DAT_143808348;
uint64_t FUN_141ac81f0(uint64_t);
void FUN_141ac8040(uint64_t);
void FUN_141ac8110(uint64_t);

void FUN_141298350(int64_t argument1,int64_t argument2,char argument3)

{
  char value1;
  
  value1 = (char)(FUN_141ac81f0((uint64_t)(argument1 + 0x238)));
  if (value1 != '\0') {
    if (((argument3 == '\0') || (DAT_143808348 != '\0')) &&
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x228)) < (uint64_t)DAT_143808330)) {
      FUN_141ac8040((uint64_t)(argument1 + 0x238));
    }
    else {
      FUN_141ac8110((uint64_t)(argument1 + 0x238));
    }
  }
  value1 = (char)(FUN_141ac81f0((uint64_t)(argument1 + 0x240)));
  if (value1 != '\0') {
    if (((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x230)) < (uint64_t)DAT_143808330) ||
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x220)) < (uint64_t)DAT_143808330)) {
      FUN_141ac8040((uint64_t)(argument1 + 0x240));
    }
    else {
      FUN_141ac8110((uint64_t)(argument1 + 0x240));
    }
  }
  return;
}
}   // namespace f4m_141298350

// @f4 0x141298430
namespace f4m_141298430 {
struct Object;

struct Member238_Object
{
	char data[0x8];
};

struct Member240_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x238];
	Member238_Object k238;
	Member240_Object k240;
};

unsigned char FUN_141ac81f0(void*);
void FUN_141ac8110(void*);
void FUN_141ac88c0(void*, unsigned char);

void FUN_141298430(Object* apThis)
{
	unsigned char r0 = FUN_141ac81f0(&apThis->k238);
	if ((unsigned char)r0)
	{
	FUN_141ac8110(&apThis->k238);
	FUN_141ac88c0(&apThis->k238, 1);
	}
	unsigned char r3 = FUN_141ac81f0(&apThis->k240);
	if ((unsigned char)r3)
	{
	FUN_141ac8110(&apThis->k240);
	FUN_141ac88c0(&apThis->k240, 1);
	}
}
}   // namespace f4m_141298430

// @f4 0x1412984b0
namespace f4m_1412984b0 {
class QueuedFile;
class BGSModelMaterialSwap;
struct NodeWrapper;

namespace BSResource {
    enum ErrorCode { ERR_NONE };
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual void CopyComponent2(BaseFormComponent* apCopy);
    virtual void CopyComponent3(BaseFormComponent* apCopy);
    virtual void CopyComponent4(BaseFormComponent* apCopy);
    virtual void CopyComponent5(BaseFormComponent* apCopy);
    virtual void CopyComponent6(BaseFormComponent* apCopy);
    virtual const BGSModelMaterialSwap* GetMaterialSwap() const;
};

class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apFile, unsigned int auiPriority) const;
    BSFixedString cModel;
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            void* pExtra;
            unsigned char bFlagA : 1;
            unsigned char bFlagB : 1;
            unsigned char bFlagC : 1;
            unsigned char bFlagD : 1;
            unsigned char bFlagE : 1;
            unsigned char bFlagF : 1;
        };
    };
}

class NiNode;

template <class T> class NiPointer {};

namespace BSResource {
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class Args> class Entry {};

    template <class E, class DB> class RHandleType {
        void* pEntry;
    };
}

namespace BSModelDB {
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiNode>,
            typename BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> > ModelHandle;

    BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}
void NodeWrapper_SetValue(NodeWrapper* apWrapper, void* apValue);
void ThreadFlag_Set(unsigned char aucFlag);

class GameMenuBase {
public:
    virtual ~GameMenuBase();
    char base[0xd8];
};

extern "C" __declspec(thread) unsigned int DAT_146a8c6d4;
extern "C" uint8_t DAT_145adbe10;

class LoadingMenu : public GameMenuBase {
public:
    void* pLoadLocation;
    void* pArtScreen;
    NodeWrapper* Upgrader[2];
    char pad100[0x18];
    BSModelDB::ModelHandle hForegroundModel;
    char pad11c[0x128];
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    char pad26c[0x11];
    bool ModelRequested;

protected:
    void SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float);
};

// src: PC_PDB_2019 0x1412984b0
void LoadingMenu::SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float)
{
    NodeWrapper_SetValue((NodeWrapper*)&Upgrader, 0);
    if (apNIFModel) {
        BSModelDB::DBTraits::ArgsType args;
        memset(&args, 0, 8);
        args.bFlagA = 1; args.bFlagB = 0; args.bFlagC = 1;
        args.bFlagD = 1; args.bFlagE = 1; args.bFlagF = 1;

        unsigned int uiPriority = DAT_146a8c6d4;
        apNIFModel->QueueChildData(0, uiPriority);
        ThreadFlag_Set(0);
        pModelMaterialSwap = apNIFModel->GetMaterialSwap();
        ModelScale = afScale;
        ModelInitialRotation = akInitialRotation;
        ModelTranslationOffset = akTranslationOffset;
        BSModelDB::Request(apNIFModel->cModel.QString(), hForegroundModel, args, 0);
        ModelRequested = true;
        DAT_145adbe10 = 1;
        ThreadFlag_Set(1);
    }
}
}   // namespace f4m_1412984b0
