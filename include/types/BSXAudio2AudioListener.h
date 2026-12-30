// BSXAudio2AudioListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSAudioListener.h"
#include "types/X3DAUDIO_LISTENER.h"

class NiPoint3;

class BSXAudio2AudioListener : public BSAudioListener
{
public:
    virtual ~BSXAudio2AudioListener();
    virtual void SetPosition(const NiPoint3 &);

    X3DAUDIO_LISTENER X3DListener;   // 0x48
};   // 0x80
