// DynamicIdleDataSingletonHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "shared/BSStaticStringT.h"

struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
class BSFixedString;
class TESObjectREFR;

class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~DynamicIdleDataSingletonHelper();
    bool GetFilePath(const char *, TESObjectREFR &, BSStaticStringT<260> &) const;
    void AddFileToLookup(const BSFixedString &);

    __declspec(align(8)) uint8_t DirectoryToFileLookup[0x30];   // BSTHashMap<unsigned int,BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllo, 0x18
    BSReadWriteLock DataLock;   // 0x48
};   // 0x50
