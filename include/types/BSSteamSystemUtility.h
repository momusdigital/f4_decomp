// BSSteamSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSystemUtility.h"

struct EncryptedAppTicketResponse_t;

struct DlcInstalled_t;
class BSSteamSystemUtility : public BSSystemUtility
{
public:
    virtual ~BSSteamSystemUtility();
    void OnUserAuthenticated(EncryptedAppTicketResponse_t *, bool);
    virtual void DoAuthenticateUser();
    virtual bool DoGetAdditionalContentIsOwned(unsigned int) const;
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int) const;

    __declspec(align(8)) uint8_t OverlayActivatedCallback[0x20];   // CCallback<BSSteamSystemUtility,GameOverlayActivated_t,0>, 0xe8
    __declspec(align(8)) uint8_t DlcInstalledCallback[0x20];   // CCallback<BSSteamSystemUtility,DlcInstalled_t,0>, 0x108
    bool bSteamInitialized;   // 0x128
    __declspec(align(8)) uint8_t UserAuthenticatedCallback[0x28];   // CCallResult<BSSteamSystemUtility,EncryptedAppTicketResponse_t>, 0x130

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void OnDLCInstalled(DlcInstalled_t *);
};   // 0x158
