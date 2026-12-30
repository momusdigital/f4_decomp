// Functions of shared/fileio/BGSPluginsFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140046d60  shared/fileio/BGSPluginsFile_Win32.cpp:29
// Always false (a trivial override).
bool PluginsFile_SupportsBackup()
{
    return false;
}

// @f4 0x140046d70  shared/fileio/BGSPluginsFile_Win32.cpp:36
// Always false (a trivial override).
bool PluginsFile_BackupExists()
{
    return false;
}

// @f4 0x140046d80  shared/fileio/BGSPluginsFile_Win32.cpp:44
// Always false (a trivial override).
bool PluginsFile_Backup()
{
    return false;
}

// @f4 0x140046d90  shared/fileio/BGSPluginsFile_Win32.cpp:52
// Always false (a trivial override).
bool PluginsFile_Restore()
{
    return false;
}
