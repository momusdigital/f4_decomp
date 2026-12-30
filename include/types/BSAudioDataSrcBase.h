// BSAudioDataSrcBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;
    void SetAsSample();
    void SetAsStream();
    void SetHasInteriorLoopData();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;

    unsigned int uiFlags;   // 0xc
};   // 0x10
