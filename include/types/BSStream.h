// BSStream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiStream.h"

class BSNodeReferences;
class NiBinaryStream;
class NiObject;
class NiObjectNET;

class BSStream : public NiStream
{
public:
    virtual ~BSStream();
    void KillObjectRefMap();
    void ObjectRefRec(NiObjectNET *, unsigned int);
    NiObjectNET *GetObjectReference(const char *);
    void FreeAllObjects();
    virtual bool Load(NiBinaryStream *);
    virtual bool Load(char *, unsigned __int64);
    virtual bool Load(const char *);
    bool Load(const char *, NiBinaryStream *);
    virtual bool Save(NiBinaryStream *);
    virtual bool Save(char *&, unsigned __int64 &);
    virtual bool Save(const char *);
    virtual bool RegisterSaveObject(NiObject *);
    static void *GetCreatorFunction(const char *);
    virtual bool LoadStream();
    virtual bool SaveStream();
    static void GetModifiedTextureFilename(char *, const char *, const char *);

    void *pObjectRefMap;   // BSTHashMap<char const *,NiObjectNET *,BSStreamObjectRefMap::MPol> *, 0x6f8
    NiPointer<BSNodeReferences> spNodeReferences;   // 0x700

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void RegisterLoadersINI(const char *);
    void LoadShaderTextures(char *);
};   // 0x708
