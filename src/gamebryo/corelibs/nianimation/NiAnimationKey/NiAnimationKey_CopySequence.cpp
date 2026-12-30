#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c2c070 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (members, the four-float constructor); the shared symbol map names the constructor
class NiQuaternion
{
public:
    NiQuaternion(float w, float x, float y, float z);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiAnimationKey;

// NiAnimationKey::ms_keysizes, ms_arrays and ms_copies (src: PDB 1.10.155), the key-type tables the shared map does
// not name
extern unsigned char NiAnimationKey_ms_keysizes[];
extern NiAnimationKey* (*NiAnimationKey_ms_arrays[])(unsigned int);
extern void (*NiAnimationKey_ms_copies[])(NiAnimationKey*, const NiAnimationKey*);

// src: PDB 1.10.155 (member, constructor, destructor, KeyContent and KeyType with their enumerators, the function
// types, GetKeyAt, GetTime, SetTime, GetKeySize, GetArrayFunction, GetCopyFunction, CopySequence and its parameters);
// a new key's time starts at -1, as the game's array construction stores it
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY = 0,
        POSKEY = 1,
        ROTKEY = 2,
        COLORKEY = 3,
        TEXTKEY = 4,
        BOOLKEY = 5,
        NUMKEYCONTENTS = 6
    };

    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    typedef NiAnimationKey* (*ArrayFunction)(unsigned int);
    typedef void (*CopyFunction)(NiAnimationKey*, const NiAnimationKey*);

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    float GetTime() const { return m_fTime; }
    void SetTime(float fTime) { m_fTime = fTime; }

    // the key at the given index of an array whose keys are keySize bytes long
    NiAnimationKey* GetKeyAt(unsigned int index, unsigned char keySize) const
    {
        return (NiAnimationKey*)((char*)this + index * keySize);
    }

    static unsigned char GetKeySize(KeyContent eContent, KeyType eType)
    {
        return NiAnimationKey_ms_keysizes[eContent * NUMKEYTYPES + eType];
    }
    static ArrayFunction GetArrayFunction(KeyContent eContent, KeyType eType)
    {
        return NiAnimationKey_ms_arrays[eContent * NUMKEYTYPES + eType];
    }
    static CopyFunction GetCopyFunction(KeyContent eContent, KeyType eType)
    {
        return NiAnimationKey_ms_copies[eContent * NUMKEYTYPES + eType];
    }

    static void CopySequence(KeyContent eContent, KeyType eType, const NiAnimationKey* pkOrigKeys,
                             unsigned int uiOrigNumKeys, float fStartTime, float fEndTime, NiAnimationKey*& pkNewKeys,
                             unsigned int& uiNewNumKeys);

    float m_fTime;
};

// src: PDB 1.10.155 (base, GetKeySize)
class NiFloatKey : public NiAnimationKey
{
public:
    static unsigned char GetKeySize(KeyType type) { return NiAnimationKey::GetKeySize(FLOATKEY, type); }
};

// src: PDB 1.10.155 (base, member); a new rotation key starts with a zero quaternion, as the game's array construction
// shows
class NiRotKey : public NiAnimationKey
{
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}

    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, constructor, destructor, Initialize, CleanUp, GetKeys, GetNumKeys, GetType)
class NiEulerRotKey : public NiRotKey
{
public:
    NiEulerRotKey()
    {
        m_uiNumKeys[0] = 0;
        m_uiNumKeys[1] = 0;
        m_uiNumKeys[2] = 0;
        m_apkKeys[0] = 0;
        m_apkKeys[1] = 0;
        m_apkKeys[2] = 0;
        m_eType[0] = NOINTERP;
        m_eType[1] = NOINTERP;
        m_eType[2] = NOINTERP;
        m_uiLastIdx[0] = 0;
        m_uiLastIdx[1] = 0;
        m_uiLastIdx[2] = 0;
        m_ucSizes[0] = 0;
        m_ucSizes[1] = 0;
        m_ucSizes[2] = 0;
    }
    ~NiEulerRotKey() {}

    // replaces the three float key sequences; each sequence's key size comes from its type
    void Initialize(NiFloatKey* pkX, unsigned int uiNumX, KeyType eTypeX, NiFloatKey* pkY, unsigned int uiNumY,
                    KeyType eTypeY, NiFloatKey* pkZ, unsigned int uiNumZ, KeyType eTypeZ)
    {
        CleanUp();

        m_uiNumKeys[0] = uiNumX;
        m_apkKeys[0] = pkX;
        m_eType[0] = eTypeX;

        m_uiNumKeys[1] = uiNumY;
        m_apkKeys[1] = pkY;
        m_eType[1] = eTypeY;

        m_uiNumKeys[2] = uiNumZ;
        m_apkKeys[2] = pkZ;
        m_eType[2] = eTypeZ;

        m_uiLastIdx[0] = 0;
        m_uiLastIdx[1] = 0;
        m_uiLastIdx[2] = 0;

        for (int axis = 0; axis < 3; axis++)
        {
            if (m_uiNumKeys[axis] != 0)
                m_ucSizes[axis] = NiFloatKey::GetKeySize(m_eType[axis]);
            else
                m_ucSizes[axis] = 0;
        }
    }

    void CleanUp();

    NiFloatKey* GetKeys(unsigned char index) const { return m_apkKeys[index]; }
    unsigned int GetNumKeys(unsigned char index) const { return m_uiNumKeys[index]; }
    KeyType GetType(unsigned char index) const { return m_eType[index]; }

    unsigned int m_uiNumKeys[3];
    KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// Copies the keys of the time range [fStartTime, fEndTime] into a new key array, their times made relative to the
// range's start. A rotation by Euler angles holds three float key sequences: each is copied the same way, and one new
// Euler key holds the copies.
void NiAnimationKey::CopySequence(KeyContent eContent, KeyType eType, const NiAnimationKey* pkOrigKeys,
                                  unsigned int uiOrigNumKeys, float fStartTime, float fEndTime,
                                  NiAnimationKey*& pkNewKeys, unsigned int& uiNewNumKeys)
{
    if (eType == EULERKEY)
    {
        NiEulerRotKey* eulerKey = (NiEulerRotKey*)pkOrigKeys->GetKeyAt(0, sizeof(NiEulerRotKey));

        NiFloatKey* apkNewFloatKeys[3];
        unsigned int auiNewNumFloatKeys[3];
        NiAnimationKey::KeyType aeFloatTypes[3];

        for (unsigned char axis = 0; axis < 3; axis++)
        {
            NiFloatKey* floatKeys = eulerKey->GetKeys(axis);
            unsigned int floatKeyCount = eulerKey->GetNumKeys(axis);
            aeFloatTypes[axis] = eulerKey->GetType(axis);

            CopySequence(FLOATKEY, aeFloatTypes[axis], floatKeys, floatKeyCount, fStartTime, fEndTime,
                         (NiAnimationKey*&)apkNewFloatKeys[axis], auiNewNumFloatKeys[axis]);
        }

        pkNewKeys = new NiEulerRotKey[1];
        uiNewNumKeys = 1;
        NiEulerRotKey* newEulerKey = (NiEulerRotKey*)pkNewKeys->GetKeyAt(0, sizeof(NiEulerRotKey));
        newEulerKey->Initialize(apkNewFloatKeys[0], auiNewNumFloatKeys[0], aeFloatTypes[0],
                                apkNewFloatKeys[1], auiNewNumFloatKeys[1], aeFloatTypes[1],
                                apkNewFloatKeys[2], auiNewNumFloatKeys[2], aeFloatTypes[2]);
    }
    else
    {
        // count the keys in the range
        uiNewNumKeys = 0;
        unsigned int key;
        unsigned char keySize = NiAnimationKey::GetKeySize(eContent, eType);
        for (key = 0; key < uiOrigNumKeys; key++)
        {
            const NiAnimationKey* origKey = pkOrigKeys->GetKeyAt(key, keySize);
            if (origKey->GetTime() < fStartTime)
                continue;
            if (origKey->GetTime() > fEndTime)
                break;

            uiNewNumKeys++;
        }

        if (uiNewNumKeys)
        {
            ArrayFunction createArray = GetArrayFunction(eContent, eType);
            pkNewKeys = createArray(uiNewNumKeys);

            // copy them, their times from the range's start
            CopyFunction copyKey = GetCopyFunction(eContent, eType);

            for (key = 0, uiNewNumKeys = 0; key < uiOrigNumKeys; key++)
            {
                const NiAnimationKey* origKey = pkOrigKeys->GetKeyAt(key, keySize);

                if (origKey->GetTime() < fStartTime)
                {
                    continue;
                }
                if (origKey->GetTime() > fEndTime)
                {
                    break;
                }

                NiAnimationKey* newKey = pkNewKeys->GetKeyAt(uiNewNumKeys, keySize);
                copyKey(newKey, origKey);
                newKey->SetTime(origKey->GetTime() - fStartTime);
                uiNewNumKeys++;
            }
        }
        else
        {
            pkNewKeys = 0;
        }
    }
}
