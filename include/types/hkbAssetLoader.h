// hkbAssetLoader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkStreamReader;

class hkbAssetLoader : public hkReferencedObject
{
public:
    virtual ~hkbAssetLoader();
    virtual void *loadAsset(const char *, const char *, const hkClass &);
    virtual void unloadAsset(const char *, const char *);
    virtual void *loadAssetFromStream(const char *, const char *, hkStreamReader *, const hkClass &);
    virtual void *loadUniqueAsset(const char *, const char *, const hkClass &);
    virtual void unloadUniqueAsset(const char *, const char *, void *);
};   // 0x10
