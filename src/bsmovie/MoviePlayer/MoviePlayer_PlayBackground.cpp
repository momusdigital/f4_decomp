#include "f4_common.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTEventSource.h"
#include "shared/BSSemaphore.h"
#include "types/BINKTEXTURESET.h"
#include "types/BSSemaphoreBase.h"


inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

struct BINK;

enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

namespace BSAudioUtil
{
    struct MasterVolumeChangedEvent;
}



enum MEM_CONTEXT
{
    MC_UI_MOVIE = 0x46
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    AutoMemContext() {}

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        const MEM_CONTEXT previous = static_cast<MEM_CONTEXT>(etMemContextS); iOldMemContext = previous;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
{
public:
    struct PlaybackSettings
    {
        bool hasOptions(unsigned char aOption) const { return (Options & aOption) != 0; }

        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    enum PLAYING_STATE
    {
        MOVIE_NOT_PLAYING = 0,
        MOVIE_PLAYING = 1,
        MOVIE_PLAYING_BACKGROUND = 2
    };

    Movie();
    virtual ~Movie();
    virtual BSEventNotifyControl ProcessEvent(const BSAudioUtil::MasterVolumeChangedEvent& arEvt, BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>*);

    bool LoadBink(const PlaybackSettings& arSettings);

    static const int DEFAULT_SOUNDTRACK;

    BINK* pBink;
    BINKTEXTURESET* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    PLAYING_STATE ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;
};






class MoviePlayer
{
public:
    MoviePlayer();
    virtual ~MoviePlayer();
    virtual void MuteAudio() = 0;
    virtual void UnmuteAudio() = 0;
    virtual void PauseMusic() = 0;
    virtual void UnPauseMusic() = 0;
    virtual void SuspendAudioThread() = 0;
    virtual void ResumeAudioThread() = 0;
    virtual void LockRenderer() = 0;
    virtual void UnlockRenderer() = 0;
    virtual unsigned int GetScreenWidth() = 0;
    virtual unsigned int GetScreenHeight() = 0;
    virtual bool IsRendererInsideFrame() = 0;
    virtual void QueueResourceDeletion(BINKTEXTURESET*) = 0;
    virtual unsigned int GetMainThreadID() = 0;

    bool PlayBackground(const Movie::PlaybackSettings& aSettings);

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)(void);
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;
};

extern "C" __declspec(dllimport) void __stdcall BinkPause(BINK* apBink, int aiPause);

Movie::Movie()
{
    pBink = 0;
    pTextureSet = 0;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = MOVIE_NOT_PLAYING;
    bLoading = false;
    Loop = false;
}


// src: PC_PDB_2019 0x142483f20
bool MoviePlayer::PlayBackground(const Movie::PlaybackSettings& aSettings)
{
    AutoMemContext memContext;
    memContext.Enter(MC_UI_MOVIE, false, __FILE__, __LINE__);
    if (pCurrentMovie)
    {
        BinkPause(pCurrentMovie->pBink, 1);
        pPausedMovie = pCurrentMovie;
        pCurrentMovie = 0;
    }
    if (bUseThreadLoadedMovie && pThreadLoadedMovie)
    {
        pCurrentMovie = pThreadLoadedMovie;
        pThreadLoadedMovie = 0;
        bUseThreadLoadedMovie = false;
    }
    else
    {
        pCurrentMovie = new Movie();
    }
    Loop = aSettings.hasOptions(2);
    bLetterBoxedSequence = aSettings.hasOptions(8);
    bStopSequence = false;
    Movie* pMovie = pCurrentMovie;
    pMovie->bLoading = true;
    const bool bLoaded = pMovie->LoadBink(aSettings);
    pMovie->bLoading = false;
    bool bResult = false;
    if (!bLoaded)
    {
        if (pCurrentMovie)
        {
            delete pCurrentMovie;
            pCurrentMovie = 0;
        }
        if (pCurrentMovie == 0 && pPausedMovie)
        {
            pCurrentMovie = pPausedMovie;
            pPausedMovie = 0;
            BinkPause(pCurrentMovie->pBink, 0);
        }
        goto done;
    }
    const bool bLoopOpt = aSettings.hasOptions(2);
    pMovie->ePlayingState = Movie::MOVIE_PLAYING_BACKGROUND;
    pMovie->Loop = bLoopOpt;
    bResult = true;
done:
    memContext.Leave();
    return bResult;
}
