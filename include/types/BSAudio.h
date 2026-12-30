// BSAudio: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BSAudioListener;
class BSFixedString;
class BSGameSound;
class BSIReverbType;
class NiPoint3;

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool Init();
    virtual void Shutdown();
    virtual void GetGameSound();
    virtual void ReleaseGameSound(BSGameSound *);
    virtual const BSFixedString &GetSystemName();
    virtual void ApplyReverbType(unsigned char, const BSIReverbType *, unsigned __int64);
    virtual void SetSpeedOfSound(float);
    virtual void PostGameSoundUpdates();
    virtual unsigned int CreateMonitor(float);
    virtual void ReleaseMonitor(unsigned int);
    virtual void GetReceiver();
    virtual void GetDeviceInfo(BSStringT<char,-1,DynamicMemoryManagementPol> &);
    const NiPoint3 &GetListenerPosition() const;

    BSAudioListener *pListener;   // 0x8
    unsigned int uiOutputChannels;   // 0x10
    bool bInitialized;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &GetListenerFront() const;
    const NiPoint3 &GetListenerTop() const;
    unsigned int QOutputChannels();
};   // 0x18
