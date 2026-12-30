// ExtraKeywords: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSExtraData;

class ExtraKeywords : public BSExtraData
{
public:
    virtual ~ExtraKeywords();
    void AddOverride(const BGSKeyword &, bool);
    void RemoveOverride(const BGSKeyword &);
    bool GetOverride(const BGSKeyword &, bool &) const;
    bool ApplyOverrides(const BGSKeyword &, bool) const;
    void LoadGame(BGSLoadGameBuffer *);
    void SaveGame(BGSSaveGameBuffer *) const;
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t Overrides[0x18];   // BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>, 0x18
    BSReadWriteLock KeywordLock;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(const ExtraKeywords &);
    unsigned int QEmpty() const;
};   // 0x38
