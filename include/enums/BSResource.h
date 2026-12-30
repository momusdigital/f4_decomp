// BSResource
// src: PC_PDB_2019
#pragma once

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE,
        EC_NOT_EXIST,
        EC_INVALID_PATH,
        EC_FILE_ERROR,
        EC_INVALID_TYPE,
        EC_MEMORY_ERROR,
        EC_BUSY,
        EC_INVALID_PARAM,
        EC_UNSUPPORTED,
    };

    enum SeekMode
    {
        SM_SET,
        SM_CUR,
        SM_END,
    };

    enum CacheEventType
    {
        ADDOP,
        COPIED,
        PAUSED,
        SETTARGET,
        ALLDONE,
    };
}
