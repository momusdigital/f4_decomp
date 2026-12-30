// NiStream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "shared/BSStreamHeader.h"
#include "shared/NiTLargeObjectArray.h"

class BSFixedString;
class NiAVObject;
class NiBinaryStream;
class NiObject;
class NiObjectGroup;
class NiSearchPath;

class NiTexture;
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char *);
    virtual bool Load(char *, unsigned __int64);
    virtual bool Load(NiBinaryStream *);
    virtual bool Save(const char *);
    virtual bool Save(char *&, unsigned __int64 &);
    virtual bool Save(NiBinaryStream *);
    virtual bool RegisterFixedString(const BSFixedString &);
    virtual bool RegisterSaveObject(NiObject *);
    virtual void ChangeObject(NiObject *);
    virtual unsigned int GetLinkIDFromObject(const NiObject *) const;
    virtual void SaveLinkID(const NiObject *);
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64);
    virtual bool LoadObjectSizeTable();
    void InsertObject(NiObject *);
    void RemoveObject(NiObject *);
    void RemoveAllObjects();
    unsigned int GetObjectCount() const;
    NiObject *GetObjectAt(unsigned int) const;
    void SetFlag(unsigned int, bool);
    static unsigned int GetVersion(unsigned int, unsigned int, unsigned int, unsigned int);
    void LoadCString(char *&);
    void SaveCString(const char *);
    void LoadFixedString(BSFixedString &);
    void SaveFixedString(const BSFixedString &);
    void LoadCStringAsFixedString(BSFixedString &);
    void ReadLinkID();
    NiObject *ResolveLinkID();
    NiObject *GetObjectFromLinkID();
    unsigned int GetNumberOfLinkIDs();
    void SetNumberOfLinkIDs(unsigned int);
    unsigned int GetIDFromGroup(NiObjectGroup *) const;
    NiBinaryStream &Istr();
    static int RegisterLoader(const char *, void *);
    static void _SDMInit();
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject *);
    void LoadRTTIString(char *);
    bool LoadRTTI();
    void SaveRTTI();
    void RTTIError(const char *);
    unsigned int GetStringID(const BSFixedString &);
    void SaveFixedStringTable();
    bool LoadFixedStringTable();
    void LoadObjectGroups();
    void UpdateObjectGroups();

    BSStreamHeader m_BSStreamHeader;   // 0x8
    __declspec(align(8)) uint8_t m_kGroups[0x30];   // BSTSmallArray<NiObjectGroup *,4>, 0x1d0
    unsigned int m_uiNifFileVersion;   // 0x200
    unsigned int m_uiNifFileUserDefinedVersion;   // 0x204
    char m_acFileName[260];   // 0x208
    bool m_bSaveLittleEndian;   // 0x30c
    bool m_bSourceIsLittleEndian;   // 0x30d
    NiSearchPath *m_pkSearchPath;   // 0x310
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;   // 0x318
    __declspec(align(8)) uint8_t m_kObjectSizes[0x20];   // NiTLargePrimitiveArray<unsigned int>, 0x338
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // 0x358
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;   // 0x378
    NiBinaryStream *m_pkIstr;   // 0x398
    NiBinaryStream *m_pkOstr;   // 0x3a0
    unsigned int m_uiLinkIndex;   // 0x3a8
    unsigned int m_uiLinkBlockIndex;   // 0x3ac
    __declspec(align(8)) uint8_t m_kRegisterMap[0x20];   // NiTPointerMap<NiObject const *,unsigned int>, 0x3b0
    unsigned short m_usNiAVObjectFlags;   // 0x3d0
    unsigned short m_usNiTimeControllerFlags;   // 0x3d2
    unsigned short m_usNiPropertyFlags;   // 0x3d4
    unsigned short StreamFlags;   // 0x3d6
    unsigned int m_uiLoad;   // 0x3d8
    unsigned int m_uiLink;   // 0x3dc
    unsigned int m_uiPostLink;   // 0x3e0
    char m_acLastLoadedRTTI[260];   // 0x3e4
    unsigned int m_uiLastError;   // 0x4e8
    char m_acLastErrorMessage[260];   // 0x4ec
    char m_acFilePath[260];   // 0x5f0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsFlagSet(unsigned int) const;
    static unsigned int GetVersionFromString(const char *);
    unsigned int GetFileVersion() const;
    void SetLastError(unsigned int);
    unsigned int ReadMultipleLinkIDs();
    NiObjectGroup *GetGroupFromID(unsigned int) const;
    void SetTexture(NiTexture *);
    void GetTexture(const char *, NiPointer<NiTexture> &) const;
    void SetSearchPath(NiSearchPath *);
    static void UnregisterLoader(const char *);
    static void RegisterPostProcessFunction(void *);
    static NiObject *CreateObjectByRTTI(const char *);
    void SetFilePath(const char *);
    bool GetNextSearchPath(char *, unsigned int);
    void FreeLoadData();
    void SetSelectiveUpdateFlagsForOldVersions();
    void SaveObjectGroups();
};   // 0x6f8
