// hkbInternal
// src: PC_PDB_2019
#pragma once

namespace hkbInternal
{
    enum HksBytecodeStrippingLevel
    {
        HKS_BYTECODE_STRIPPING_NONE,
        HKS_BYTECODE_STRIPPING_PROFILING,
        HKS_BYTECODE_STRIPPING_ALL,
    };

    enum HksError
    {
        HKS_NO_ERROR,
        LUA_ERRSYNTAX = -4,
        LUA_ERRFILE = -5,
        LUA_ERRRUN = -100,
        LUA_ERRMEM = -200,
        LUA_ERRERR = -300,
        HKS_THROWING_ERROR = -500,
        HKS_GC_YIELD = 1,
    };

    enum HksObjectType
    {
        TANY = -2,
        TNONE,
        TNIL,
        TBOOLEAN,
        TLIGHTUSERDATA,
        TNUMBER,
        TSTRING,
        TTABLE,
        TFUNCTION,
        TUSERDATA,
        TTHREAD,
        TIFUNCTION,
        TCFUNCTION,
        TUI64,
        TSTRUCT,
        NUM_TYPE_OBJECTS = 0xe,
    };

    enum HksBytecodeSharingMode
    {
        HKS_BYTECODE_SHARING_OFF,
        HKS_BYTECODE_SHARING_ON,
        HKS_BYTECODE_SHARING_SECURE,
    };
}
