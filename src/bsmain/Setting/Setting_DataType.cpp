// src: PC_PDB_2019 0x141c92180
#include "Setting.h"

enum Setting::SETTING_TYPE : int {
    ST_BINARY = 0,
    ST_CHAR = 1,
    ST_UCHAR = 2,
    ST_INT = 3,
    ST_UINT = 4,
    ST_FLOAT = 5,
    ST_STRING = 6,
    ST_RGB = 7,
    ST_RGBA = 8,
    ST_NONE = 9
};

Setting::SETTING_TYPE Setting::DataType(const char* apKey) {
    SETTING_TYPE type = ST_NONE;
    if (apKey) {
        switch (apKey[0]) {
        case 'b': type = ST_BINARY; break;
        case 'c': type = ST_CHAR; break;
        case 'f': type = ST_FLOAT; break;
        case 'h': type = ST_UCHAR; break;
        case 'i': type = ST_INT; break;
        case 'u': type = ST_UINT; break;
        case 'S':
        case 's': type = ST_STRING; break;
        case 'r': type = ST_RGB; break;
        case 'a': type = ST_RGBA; break;
        }
    }
    return type;
}
