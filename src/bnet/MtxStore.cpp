// Functions of bnet/MtxStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1425acbd0
// src: PC_PDB_2019 0x1425acbd0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_zh_cn[];
extern uint8_t str_zh_tw[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_2[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_3[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_4[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_5[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_6[];
extern uint8_t str_es_mx[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_7[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_8[];
extern uint8_t str_pt_br[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_9[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_10[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_11[];
uint64_t bnet_impl_StringUtil_AsciiCaseCompare(uint64_t, uint8_t*);

uint32_t bnet_MtxStore_LanguageStringToEnum(uint64_t a0)
{
    uint64_t asciiCaseCompare;
    uint64_t asciiCaseCompare2;
    uint64_t asciiCaseCompare3;
    uint64_t asciiCaseCompare4;
    uint64_t asciiCaseCompare5;
    uint64_t asciiCaseCompare6;
    uint64_t asciiCaseCompare7;
    uint64_t asciiCaseCompare8;
    uint64_t asciiCaseCompare9;
    uint64_t asciiCaseCompare10;
    uint64_t asciiCaseCompare11;
    uint64_t asciiCaseCompare12;
    uint64_t asciiCaseCompare13;
    uint64_t asciiCaseCompare14;
    uint64_t asciiCaseCompare15;
    asciiCaseCompare = bnet_impl_StringUtil_AsciiCaseCompare(a0, str_zh_cn);
    if (((uint32_t)asciiCaseCompare == 0)) {
        return (uint32_t)(uint64_t)0;
    } else {
        asciiCaseCompare2 = bnet_impl_StringUtil_AsciiCaseCompare(a0, str_zh_tw);
        if (((uint32_t)asciiCaseCompare2 == 0)) {
            return 1;
        } else {
            asciiCaseCompare3 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data);
            if (((uint32_t)asciiCaseCompare3 == 0)) {
                return 2;
            } else {
                asciiCaseCompare4 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_2);
                if (((uint32_t)asciiCaseCompare4 == 0)) {
                    return 3;
                } else {
                    asciiCaseCompare5 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_3);
                    if (((uint32_t)asciiCaseCompare5 == 0)) {
                        return 4;
                    } else {
                        asciiCaseCompare6 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_4);
                        if (((uint32_t)asciiCaseCompare6 == 0)) {
                            return 5;
                        } else {
                            asciiCaseCompare7 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_5);
                            if (((uint32_t)asciiCaseCompare7 == 0)) {
                                return 6;
                            } else {
                                asciiCaseCompare8 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_6);
                                if (((uint32_t)asciiCaseCompare8 == 0)) {
                                    return 7;
                                } else {
                                    asciiCaseCompare9 = bnet_impl_StringUtil_AsciiCaseCompare(a0, str_es_mx);
                                    if (((uint32_t)asciiCaseCompare9 == 0)) {
                                        return 8;
                                    } else {
                                        asciiCaseCompare10 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_7);
                                        if (((uint32_t)asciiCaseCompare10 == 0)) {
                                            return 9;
                                        } else {
                                            asciiCaseCompare11 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_8);
                                            if (((uint32_t)asciiCaseCompare11 == 0)) {
                                                return 0xa;
                                            } else {
                                                asciiCaseCompare12 = bnet_impl_StringUtil_AsciiCaseCompare(a0, str_pt_br);
                                                if (((uint32_t)asciiCaseCompare12 == 0)) {
                                                    return 0xb;
                                                } else {
                                                    asciiCaseCompare13 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_9);
                                                    if (((uint32_t)asciiCaseCompare13 == 0)) {
                                                        return 0xc;
                                                    } else {
                                                        asciiCaseCompare14 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_10);
                                                        if (((uint32_t)asciiCaseCompare14 == 0)) {
                                                            return 0xd;
                                                        } else {
                                                            asciiCaseCompare15 = bnet_impl_StringUtil_AsciiCaseCompare(a0, bnet_MtxStore_LanguageStringToEnum_data_11);
                                                            return ((uint32_t)((uint32_t)asciiCaseCompare15 != 0) + 0xe);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
