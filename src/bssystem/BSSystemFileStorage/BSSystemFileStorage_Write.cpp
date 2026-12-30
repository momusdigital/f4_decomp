#include "f4_common.h"

class BSSystemFile;
class BSSystemFileStorage;
namespace BSStorageDefs {
enum ErrorCode {};
}
class BSSystemFile {
public:
    enum ErrorCode {};
    friend class ::BSSystemFileStorage;
private:
    ::BSSystemFile::ErrorCode DoWrite(void const *, unsigned __int64, unsigned __int64 &) const;
};
class BSSystemFileStorage {
public:
    virtual ::BSStorageDefs::ErrorCode Write(unsigned __int64 aNumBytes, unsigned char const *const apBytes);
};

// src: PC_PDB_2019 0x141b62d50
::BSStorageDefs::ErrorCode BSSystemFileStorage::Write(unsigned __int64 aNumBytes, unsigned char const *const apBytes)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a2 = (uint8_t *)apBytes;
    uint32_t BVar1;
    uint32_t EVar2;
    uint64_t bytesWritten;

    if (self[0x31] != (uint8_t)0x0) {
        bytesWritten = 0;
        while ((aNumBytes != 0 && (self[0x32] != (uint8_t)0x0))) {
            EVar2 = ((uint32_t)(((::BSSystemFile *)((uint8_t *)(self + 0x20)))->DoWrite((void const *)(a2 + bytesWritten), aNumBytes, *(unsigned __int64 *)(&bytesWritten))));
            *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) & 0x80000000;
            *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) | EVar2;
            if ((EVar2 != 0) || (BVar1 = (uint8_t)0x1, bytesWritten == 0)) {
                BVar1 = (uint8_t)0x0;
            }
            self[0x32] = BVar1;
            aNumBytes = aNumBytes - bytesWritten;
        }
        return (::BSStorageDefs::ErrorCode)((uint32_t)(self[0x32] == (uint8_t)0x0));
    }
    return (::BSStorageDefs::ErrorCode)(2);
}
