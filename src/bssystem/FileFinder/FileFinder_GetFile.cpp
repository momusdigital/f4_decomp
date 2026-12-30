#include "f4_common.h"
#include "types/FileFinder.h"
typedef uint64_t vfunc_t(...);

enum ARCHIVE_TYPE {};
class ArchiveFile;
class ArchiveManager;
class MemoryManager;
void * AllocateDefaultAlignedBytes(unsigned __int64);
uint8_t * FileFinder_GetFile_2(char *a1,uint32_t a2,uint32_t a3,uint32_t a4);
class ArchiveManager {
public:
    static ::ArchiveFile * GetFile(char const *, unsigned int, ::ARCHIVE_TYPE);
};
class MemoryManager {
    friend uint8_t * ::FileFinder_GetFile_2(char *a1,uint32_t a2,uint32_t a3,uint32_t a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * FileFinder_pFinder;

uint64_t BSFile_ctor_char(uint8_t *, char *, uint32_t, uint64_t, bool);

uint8_t * FileFinder_GetFile_2(char *apName,uint32_t aeMode,uint32_t aiSize,uint32_t aiArchiveType)
{
    uint32_t FVar1;
    uint8_t *v2;
    uint8_t *v3;
    char pfileName [784];

    v3 = (uint8_t *)0x0;
    if (FileFinder_pFinder != (uint8_t *)0x0) {
        if (aeMode == 1) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x1b0, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                v3 = (uint8_t *)BSFile_ctor_char(v2,apName,1,(uint64_t)aiSize,false);
            }
        }
        else {
            FVar1 = ((uint32_t)(((::FileFinder *)(FileFinder_pFinder))->Exist((char const *)(apName), pfileName, 0, aiArchiveType)));
            if (FVar1 != 0) {
                if (FVar1 == 2) {
                    v3 = (uint8_t *)((uint8_t *)(::ArchiveManager::GetFile((char const *)(pfileName), aiSize, (::ARCHIVE_TYPE)(aiArchiveType))));
                }
                else {
                    v2 = ((uint8_t *)(::AllocateDefaultAlignedBytes(0x1b0)));
                    if (v2 != (uint8_t *)0x0) {
                        v3 = (uint8_t *)BSFile_ctor_char(v2,pfileName,aeMode,(uint64_t)aiSize,false);
                    }
                    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v3 + 0x48)))(v3,0,0);
                }
            }
        }
    }
    return v3;
}
