// BGSUnloadedFormBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "shared/BGSSaveLoadBuffer.h"

class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;

class BGSUnloadedFormBuffer
{
public:
    void Save(BGSSaveLoadFile *, unsigned int, BGSChangeFlags);
    void Load(BGSSaveLoadFile *);
    unsigned int CopyData(char *, unsigned int) const;
    void FillLoadFormBuffer(BGSLoadFormBuffer &);
    void Initialize(char *, unsigned int, ENUM_FORM_ID, unsigned char);
    void Initialize(BGSSaveFormBuffer *);
    bool CheckBuffer() const;
    ENUM_FORM_ID GetFormType() const;
    unsigned char GetVersion() const;
    unsigned int GetDataSize() const;
    unsigned int GetUncompressedSize() const;
    unsigned int GetOverhead() const;

    BGSSaveLoadBuffer Buffer;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetSizeType() const;
    void DeleteBuffer();
    unsigned int QBufferOffset() const;
};   // 0x8
