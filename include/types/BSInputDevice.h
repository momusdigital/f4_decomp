// BSInputDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedStringCS;

class NiBinaryStream;
class BSInputDevice
{
public:
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual bool IsConnected() const;
    virtual ~BSInputDevice();
    virtual void ClearInputState();
    bool GetButtonNameFromID(int, BSFixedStringCS &) const;
    unsigned int GetButtonIDFromName(const BSFixedStringCS &) const;
    bool GetKeyCodeFromID(int, unsigned int &) const;
    void ParseFileLine(const char *, unsigned int);
    void ClearButtonMap();
    void CreateButtonEvent(int, float, float, float);
    void CreateButtonEvent(int, float, bool, bool);

    int eDeviceType;   // 0x8
    int _DeviceID;   // 0xc
    __declspec(align(8)) uint8_t DeviceButtons[0x30];   // BSTHashMap<unsigned int,BSInputDevice::InputButton *,BSTDefaultScatterTable>, 0x10
    __declspec(align(8)) uint8_t ButtonNameIDMap[0x30];   // BSTHashMap<BSFixedStringCS,unsigned int,BSTDefaultScatterTable>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool LoadButtonInfoFromStream(NiBinaryStream &);
    bool LoadButtonInfoFromFile(const char *);
};   // 0x70
