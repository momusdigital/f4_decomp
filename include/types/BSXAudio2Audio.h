// BSXAudio2Audio: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSAudio.h"

struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;

struct IXAudio2;
class BSXAudio2Audio : public BSAudio
{
public:
    virtual ~BSXAudio2Audio();
    IXAudio2MasteringVoice *QMasteringVoice(bool) const;
    unsigned int QChannelMask() const;
    void ReleaseSourceVoice(IXAudio2SourceVoice *);
    void SetReverbSendOnVoice(IXAudio2SourceVoice *, const unsigned int, const float, unsigned char, bool);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice *, unsigned int, unsigned int, float, bool);
    virtual bool Init();
    virtual void Shutdown();
    virtual unsigned int CreateMonitor(float);
    virtual void ReleaseMonitor(unsigned int);
    static void InitSDM();

    unsigned char X3DInstance[20];   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    IXAudio2 *QXAudio2InstancePtr() const;
    static void KillSDM();
};   // 0x30
