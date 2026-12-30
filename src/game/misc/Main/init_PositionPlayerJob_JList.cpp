#include "f4_common.h"
#include <stdlib.h>
#include "shared/BSEventFlag.h"

// src: PC_PDB_2019 0x142a9f6b0
// PositionPlayerJob::`dynamic initializer for 'JList''

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
};


extern "C" { extern char PositionPlayerJob_JList[]; }
extern "C" void BSJobs_JobList_ctor(void*, const BSFixedString&, unsigned char, unsigned int, unsigned int, unsigned int, bool, ::BSEventFlag*, bool);
extern "C" void atexit_PositionPlayerJob_JList();

void init_PositionPlayerJob_JList()
{
    BSJobs_JobList_ctor(PositionPlayerJob_JList, BSFixedString("PositionPlayerJobList"), 1, 1, 1, 0, false, 0, false);
    atexit(atexit_PositionPlayerJob_JList);
}
