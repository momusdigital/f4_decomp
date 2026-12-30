#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "shared/BSEventFlag.h"
// src: PC_PDB_2019 0x142a9cfd0
class BSFixedString { public: BSFixedString(const char*) throw(); ~BSFixedString() throw(); };
namespace BSJobs { class JobList { public:
  JobList(const BSFixedString&, unsigned char, unsigned int, unsigned int, unsigned int, bool, ::BSEventFlag*, bool) throw();
  ~JobList() throw(); }; }
extern "C" char LoadGameJob_JList[];
extern "C" void atexit_LoadGameJob_JList(void);

void init_LoadGameJob_JList(void)
{
    BSJobs::JobList* p = (BSJobs::JobList*)LoadGameJob_JList;
    p->BSJobs::JobList::JobList(BSFixedString("LoadGameJobList"), (unsigned char)1, 1u, 1u, 0u, false, (::BSEventFlag*)0, false);
    atexit(atexit_LoadGameJob_JList);
}
