// BGSStoryEventManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"

class BGSRegisteredStoryEvent;
class BGSStoryEvent;
class BGSStoryEventMember;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int RegisterEvent(const char *, const char *, BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator> *, bool);
    const BGSRegisteredStoryEvent *GetEventData(unsigned int) const;
    unsigned int GetEventIndex(unsigned int) const;
    unsigned int GetEventMemberIndex(unsigned int, unsigned int) const;
    const BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator> *GetEventMemberArray(unsigned int) const;
    void BuildDisplayStringsForEvent(void *, const BGSStoryEvent &);
    void BuildDisplayStringForEvent(char *, unsigned int, const BGSStoryEvent &);
    unsigned int AddEvent(unsigned int, const void *);
    void ProcessEvents();

    BSTArray<BGSRegisteredStoryEvent,BSTArrayHeapAllocator> RegisteredEventArray;   // 0x0
    __declspec(align(8)) uint8_t RegisteredEventIDMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x18
    BSTArray<BGSStoryEvent,BSTArrayHeapAllocator> EventArray;   // 0x48
    BSSpinLock EventArrayLock;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QEventCount() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
};   // 0x68
