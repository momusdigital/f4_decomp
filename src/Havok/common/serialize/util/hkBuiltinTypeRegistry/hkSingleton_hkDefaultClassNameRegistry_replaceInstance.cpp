extern "C" unsigned char hkSingleton_hkDefaultClassNameRegistry_s_instance[];
#define s_instance hkSingleton_hkDefaultClassNameRegistry_s_instance
#include "hkPlanarPrelude.h"

struct hkDefaultClassNameRegistry : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141506a40
template void hkSingleton<hkDefaultClassNameRegistry>::replaceInstance(hkDefaultClassNameRegistry *);
