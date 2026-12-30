// Functions of shared/tesforms/character/TESTopicInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "types/BSFixedStringCS.h"

// @f4 0x140623f50  shared/tesforms/character/TESTopicInfo.cpp:2211
class BSFixedString
{
public:
    ~BSFixedString() throw();
    void* pData;
};


void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct PAFinder_ctor_
{
    PAFinder_ctor_(const BSFixedString& arPlayerName, BSFixedStringCS& arOutDisplayName, BSFixedString& arOutFileName);
    ~PAFinder_ctor_() throw()
    {
        if (entries.data)
        {
            BSFixedString* it = (BSFixedString*)entries.data;
            if (count.size)
            {
                size_t remaining = count.size;
                do
                {
                    it->~BSFixedString();
                    ++it;
                    --remaining;
                } while (remaining);
            }
            entries.Deallocate();
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
    }
    void PADataVisitor_VisitEachPlayerAddress();

    void* pad00;
    BSScrapArrayAllocator entries;      // 0x08
    BSTArrayBase count;                 // 0x20
    char pad24[0x3c - 0x24];
    bool found;                         // 0x3c
    char pad3d[3];
};

// src: PC_PDB_2019 0x140623f50
bool FindPlayerAddressData(const BSFixedString& arPlayerName, BSFixedStringCS& arOutDisplayName, BSFixedString& arOutFileName)
{
    PAFinder_ctor_ finder(arPlayerName, arOutDisplayName, arOutFileName);
    finder.PADataVisitor_VisitEachPlayerAddress();
    return finder.found;
}
