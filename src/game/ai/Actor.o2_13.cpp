// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "AIProcess.h"

// @f4 0x140dbb280  game/ai/Actor.cpp:30644
class Actor;
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class NiCamera;

// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData
{
public:
    NiUpdateData(float afTime, uint32_t auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                // 00
    NiCamera* pCamera;          // 08
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

// src: PC_PDB_2019
class NiAVObject
{
public:
    void Update(NiUpdateData& arData) throw();
};


// Main::MenuRootCamera  src: PC_PDB_2019
NiCamera* Main_WorldRootCamera() throw();

// AIProcess::ForEachMuzzleFlash<lambda>  src: PC_PDB_2019 (the lambda type can't be named here)
struct UpdateMuzzleFlashFunctor
{
    class Actor* pActor;
};
void AIProcess_ForEachMuzzleFlash_lambda_866ea7a0(AIProcess* apProcess, UpdateMuzzleFlashFunctor* apFunctor) throw();

// global settings object; bit 1 of +0x360 asks for immediate scene graph updates
struct UpdateSettings
{
    char m_unk000[0x360];
    bool GetImmediateSceneGraphUpdates() const { return (uiFlags >> 1) & 1; }

    uint32_t uiFlags;   // 360
};
extern UpdateSettings* pSaveLoadGame;

// the frame's update time
extern float fCellAppTime;

// src: PC_PDB_2019 (TESObjectREFR vtable; slot 140 is Get3D() const)
class Actor
{
public:
    enum
    {
        FLAG_UPDATE_SCENE_GRAPH = 1
    };

    virtual ~Actor();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const throw();

    void UpdateSceneGraph(bool abSkipQueue) throw();

    char m_unk008[0x2c8];
    uint32_t m_uFlags;          // 2d0
    char m_unk2d4[0x2c];
    AIProcess* pCurrentProcess; // 300
};

// src: PC_PDB_2019 0x140dbb280
void Actor::UpdateSceneGraph(bool abSkipQueue) throw()
{
    MemoryContextScope scope(0x65);
    if (!abSkipQueue && !pSaveLoadGame->GetImmediateSceneGraphUpdates())
    {
        m_uFlags |= FLAG_UPDATE_SCENE_GRAPH;
        return;
    }
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        NiUpdateData updateData(fCellAppTime, 0x301);
        updateData.pCamera = Main_WorldRootCamera();
        p3D->Update(updateData);
        UpdateMuzzleFlashFunctor functor = { this };
        AIProcess_ForEachMuzzleFlash_lambda_866ea7a0(pCurrentProcess, &functor);
    }
}
