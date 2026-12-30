// MoviePlayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSemaphore.h"

struct BINKTEXTURESET;
class Movie;

class MoviePlayer
{
public:
    virtual ~MoviePlayer();
    virtual void MuteAudio();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void SuspendAudioThread();
    virtual void ResumeAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual unsigned int GetScreenWidth();
    virtual unsigned int GetScreenHeight();
    virtual bool IsRendererInsideFrame();
    virtual void QueueResourceDeletion(BINKTEXTURESET *);
    virtual unsigned int GetMainThreadID();
    void Initialize(bool);
    bool Update();
    void Stop();
    bool GetPlayingBackground();
    void PlaySequence(char *);
    void StartSequence(const char *, bool, int);
    float CalculateScale(unsigned int, unsigned int, bool);
    float CalculateXOffset(float, unsigned int, bool);
    float CalculateYOffset(float, unsigned int, bool);
    void SetSequenceThreadPriority(int);
    static unsigned long MovieLoadingThread(void *);
    static unsigned long MovieLoadingThreadWithSettings(void *);
    void ThreadLoadMovie(const char *, void *);
    void ThreadLoadMovieWithSettings(void *, void *);

    void *hMovieLoadingThreadHandle;   // 0x8
    void *hSequenceThreadHandle;   // 0x10
    Movie *pCurrentMovie;   // 0x18
    Movie *pPausedMovie;   // 0x20
    Movie *pThreadLoadedMovie;   // 0x28
    bool bUseThreadLoadedMovie;   // 0x30
    void *fpThreadLoadCallback;   // function *, 0x38
    bool bWaitingForSequenceToEnd;   // 0x40
    bool bStopSequence;   // 0x41
    bool bLetterBoxedSequence;   // 0x42
    bool Loop;   // 0x43
    int iCurrentSequenceThreadPriority;   // 0x44
    BSSemaphore OpenBinkSema;   // 0x48
    bool bBinkOpenSignaled;   // 0x50
    bool StreamingInstallComplete;   // 0x51

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void ClearPreloaded();
    void Pause();
    bool GetPlayingSequence();
    static unsigned long PlaySequenceThread(void *);
    void StopSequence();
    void WaitForSequenceToBegin();
    void WaitForSequenceToEnd();
    void SetThreadLoadedMovie(Movie *);
    void SignalBinkOpen();
};   // 0x58
