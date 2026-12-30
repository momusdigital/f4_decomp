// Functions of game/misc/BGSMoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#include "Setting.h"
#include "types/BINKTEXTURESET.h"
#include "types/MovieResource.h"

// @f4 0x140d1d3f0  game/misc/BGSMoviePlayer.cpp:38
void MoviePlayer_StopCurrentMovie(char*);
extern char* pMoviePlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_Destroy()
{
    char* value1 = pMoviePlayer;
    MoviePlayer_StopCurrentMovie(value1);
    char* value3 = pMoviePlayer;
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(value3);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
    }
    pMoviePlayer = 0;
}

// @f4 0x140d1d430  game/misc/BGSMoviePlayer.cpp:45
namespace ns_BGSMoviePlayer_ctor {
extern "C" void MoviePlayer_ctor(void* self);
extern "C" void* BSAudioManager_QInstance();
extern "C" void MoviePlayer_Initialize(void* self, uint8_t flag);
extern "C" void* BGSMoviePlayer_vftable;

struct BGSMoviePlayer {
    void* vtable;
};

extern "C" BGSMoviePlayer* BGSMoviePlayer_ctor(BGSMoviePlayer* self)
{
    MoviePlayer_ctor(self);
    self->vtable = &BGSMoviePlayer_vftable;
    uint8_t* p = static_cast<uint8_t*>(BSAudioManager_QInstance());
    MoviePlayer_Initialize(self, p[0x20c] & 1);
    return self;
}
}   // namespace ns_BGSMoviePlayer_ctor

// @f4 0x140d1d470  game/misc/BGSMoviePlayer.cpp:50
namespace ns_BGSMoviePlayer_dtor {
extern void* BGSMoviePlayer_vftable[];
void MoviePlayer_Shutdown(void* apThis);
void MoviePlayer_dtor(void* apThis);

void BGSMoviePlayer_dtor(void** apThis)
{
	*apThis = BGSMoviePlayer_vftable;
	MoviePlayer_Shutdown(apThis);
	MoviePlayer_dtor(apThis);
}
}   // namespace ns_BGSMoviePlayer_dtor

// @f4 0x140d1d4a0  game/misc/BGSMoviePlayer.cpp:56
namespace ns_BGSMoviePlayer_MuteAudio {
extern int uMovieFadeGameAudioMS_uValue_str;
void TESAudio_PauseUnpauseAllAudio(unsigned char, int);

void BGSMoviePlayer_MuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(1, uMovieFadeGameAudioMS_uValue_str);
}
}   // namespace ns_BGSMoviePlayer_MuteAudio

// @f4 0x140d1d4c0  game/misc/BGSMoviePlayer.cpp:62
extern int uMovieFadeGameAudioMS_uValue_str;
void TESAudio_PauseUnpauseAllAudio(int, int);

void BGSMoviePlayer_UnmuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(0, uMovieFadeGameAudioMS_uValue_str);
}

// @f4 0x140d1d4e0  game/misc/BGSMoviePlayer.cpp:69
namespace ns_BGSMoviePlayer_PauseMusic {
void BSMusicEvent_ProcessEvent(void*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_PauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = str_empty;
    out1.f8 = 0x3;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace ns_BGSMoviePlayer_PauseMusic

// @f4 0x140d1d520  game/misc/BGSMoviePlayer.cpp:75
namespace ns_BGSMoviePlayer_UnPauseMusic {
void BSMusicEvent_ProcessEvent(void*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_UnPauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = str_empty;
    out1.f8 = 0x4;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace ns_BGSMoviePlayer_UnPauseMusic

// @f4 0x140d1d560  game/misc/BGSMoviePlayer.cpp:81
namespace ns_BGSMoviePlayer_LockRenderer {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Lock(void*);

void* BGSMoviePlayer_LockRenderer(void) {
    return BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
}
}   // namespace ns_BGSMoviePlayer_LockRenderer

// @f4 0x140d1d580  game/misc/BGSMoviePlayer.cpp:87
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Unlock(void*);

void* BGSMoviePlayer_UnlockRenderer(void) {
    return BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}

// @f4 0x140d1d5a0  game/misc/BGSMoviePlayer.cpp:93
// mov eax, dword ptr [rip -> BSGraphics_gState_uiBackBufferWidth]. // src: reasoned name

extern "C" { extern int BSGraphics_gState_uiBackBufferWidth; }

int BGSMoviePlayer_GetScreenWidth(void)
{
    return BSGraphics_gState_uiBackBufferWidth;
}

// @f4 0x140d1d5b0  game/misc/BGSMoviePlayer.cpp:99
// mov eax, dword ptr [rip -> BSGraphics_gState_uiBackBufferHeight]. // src: reasoned name

extern "C" { extern int BSGraphics_gState_uiBackBufferHeight; }

int BGSMoviePlayer_GetScreenHeight(void)
{
    return BSGraphics_gState_uiBackBufferHeight;
}

// @f4 0x140d1d5c0  game/misc/BGSMoviePlayer.cpp:105
extern uint8_t BSGraphics_gState_bInsideFrame;

uint32_t BGSMoviePlayer_IsRendererInsideFrame()
{
    return BSGraphics_gState_bInsideFrame;
}

// @f4 0x140d1d5d0  game/misc/BGSMoviePlayer.cpp:112


extern unsigned int Main_iFrameCounter;

void __fastcall DeferredDeleter_Add_MovieResource(MovieResource *pResource);

void __fastcall BGSMoviePlayer_QueueResourceDeletion(void * /*this*/, BINKTEXTURESET *apTextureSet)
{
    MovieResource del;

    del.pTextureSet = apTextureSet;
    del.uiQueueFrame = Main_iFrameCounter;
    DeferredDeleter_Add_MovieResource(&del);
}

// @f4 0x140d1d600  game/misc/BGSMoviePlayer.cpp:119
struct BGSMoviePlayer_GetMainThreadID_State
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

extern BGSMoviePlayer_GetMainThreadID_State* appMain;

// Reasoned: the global state's value, or 0 without a state.
uint32_t BGSMoviePlayer_GetMainThreadID()
{
    BGSMoviePlayer_GetMainThreadID_State* state = appMain;
    if (state)
        return state->value;
    return 0;
}

// @f4 0x140d1d620  game/misc/BGSMoviePlayer.h:32
struct Object
{
    Object* MovieResource_ctor(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object* Object::MovieResource_ctor(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}

// @f4 0x140d1d630
void MoviePlayer_Shutdown(void* object);
extern const void* const BGSMoviePlayer_vftable[];
void MoviePlayer_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSMoviePlayer; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSMoviePlayer(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSMoviePlayer_vftable;
    MoviePlayer_Shutdown(object);
    MoviePlayer_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140d1d6a0  game/misc/BGSMoviePlayer.h:53
namespace ns_BGSMoviePlayer_ResumeAudioThread {
class BGSMoviePlayer;

// src: RTTI (slot 6 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_ResumeAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace ns_BGSMoviePlayer_ResumeAudioThread

// @f4 0x140d1d6b0  game/misc/BGSMoviePlayer.h:52
namespace ns_BGSMoviePlayer_SuspendAudioThread {
class BGSMoviePlayer;

// src: RTTI (slot 5 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_SuspendAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace ns_BGSMoviePlayer_SuspendAudioThread

// @f4 0x142a9e870  game/misc/BGSMoviePlayer.cpp:25
namespace ns_init_BGSMoviePlayer_sIntroMovie {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroMovie;   // INISetting "sIntroMovie:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSMoviePlayer_sIntroMovie();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroMovie:General": registers it with the INISettingCollection.
// src: STRING "sIntroMovie:General" (the key of the setting at BGSMoviePlayer_sIntroMovie)
void InitINISetting_sIntroMovie_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSMoviePlayer_sIntroMovie);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSMoviePlayer_sIntroMovie);
}
}   // namespace ns_init_BGSMoviePlayer_sIntroMovie

// @f4 0x142a9e8d0  game/misc/BGSMoviePlayer.cpp:24


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroSequence;   // INISetting "sIntroSequence:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSMoviePlayer_sIntroSequence();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroSequence:General": registers it with the INISettingCollection.
// src: STRING "sIntroSequence:General" (the key of the setting at BGSMoviePlayer_sIntroSequence)
void InitINISetting_sIntroSequence_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSMoviePlayer_sIntroSequence);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSMoviePlayer_sIntroSequence);
}

// @f4 0x142bd9080
namespace ns_atexit_BGSMoviePlayer_fChancesToPlayAlternateIntro {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fChancesToPlayAlternateIntro:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_fChancesToPlayAlternateIntro;

void SettingDestructor_fChancesToPlayAlternateIntro_General()
{
    BGSMoviePlayer_fChancesToPlayAlternateIntro = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_fChancesToPlayAlternateIntro);

    Setting_dtor(&BGSMoviePlayer_fChancesToPlayAlternateIntro);
}
}   // namespace ns_atexit_BGSMoviePlayer_fChancesToPlayAlternateIntro

// @f4 0x142bd90c0
namespace ns_atexit_BGSMoviePlayer_sIntroMovie {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "sIntroMovie:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroMovie;

void SettingDestructor_sIntroMovie_General()
{
    BGSMoviePlayer_sIntroMovie = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_sIntroMovie);

    Setting_dtor(&BGSMoviePlayer_sIntroMovie);
}
}   // namespace ns_atexit_BGSMoviePlayer_sIntroMovie

// @f4 0x142bd9100
namespace ns_atexit_BGSMoviePlayer_sIntroSequence {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "sIntroSequence:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroSequence;

void SettingDestructor_sIntroSequence_General()
{
    BGSMoviePlayer_sIntroSequence = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_sIntroSequence);

    Setting_dtor(&BGSMoviePlayer_sIntroSequence);
}
}   // namespace ns_atexit_BGSMoviePlayer_sIntroSequence
