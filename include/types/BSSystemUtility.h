// BSSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSInputDevice;
class BSSysInfoSystemUtility;

class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();
    virtual void GetAuthenticationInfo(char *&, unsigned __int64 &);
    virtual bool QHardwareDipSwitch(unsigned int);
    virtual void DoInitialize(const char *, const char *, unsigned int, bool, bool);
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual bool DoGetUserSignedIn() const;
    virtual void DoGetUserName(char *, unsigned __int64) const;
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync(void *);
    virtual void DoDisplayMarketplaceDialog(unsigned int);
    virtual bool DoGetAdditionalContentIsOwned(unsigned int) const;
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int) const;
    virtual bool DoGetAdditionalContentIsAvailable(unsigned int) const;
    virtual bool DoGetAdditionalContentIsDownloaded(unsigned int) const;
    virtual bool DoDeleteAdditionalContent(unsigned int);
    virtual const char *DoGetAdditionalContentDataPrefix(unsigned int) const;
    virtual void DoRequireMinimumProcessorResources(bool);
    virtual bool DoSetUserFromController(BSInputDevice *);
    virtual void DoResumeDeferredSignOut();
    virtual void DoAuthenticateUser();
    static BSSystemUtility &QInstance();
    void Initialize(const char *, const char *, unsigned int, bool, bool, const void *, const void *);
    void Destroy();
    void Update();
    bool GetUserSignedIn() const;
    void AuthenticateUser();
    void DisplayNoUserWarningDialog();
    bool GetAdditionalContentIsInstalled(unsigned int) const;
    BSSysInfoSystemUtility &QSystemInfoUtility();
    void SetLostFocus(bool);
    void RequireMinimumProcessorResources(bool);

    char cTitle[128];   // 0x8
    const void *pTitleNetworkId;   // 0x88
    const void *pTitleNetworkSignature;   // 0x90
    void *pEventNotificationCallback;   // function *, 0x98
    void *pFocusNotificationCallback;   // function *, 0xa0
    void *pUserAuthNotificationCallback;   // function *, 0xa8
    unsigned int MainThreadID;   // 0xb0
    bool bVisible;   // 0xb4
    int eRegion;   // 0xb8
    bool bLostFocus;   // 0xbc
    bool bExitApp;   // 0xbd
    __declspec(align(8)) uint8_t NoUserWarningDialog[0x20];   // std::function<void __cdecl(void)>, 0xc0
    int iRequireMinimumProcessor;   // 0xe0
    bool UserEngaged;   // 0xe4
    bool DLCNewlyInstalled;   // 0xe5

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetUserNameA(char *, unsigned __int64) const;
    bool QUserDisengaged() const;
    void DisplaySelectUserDialogAsync(void *);
    void DisplayMarketplaceDialog(unsigned int);
    bool GetAdditionalContentIsOwned(unsigned int) const;
    bool GetAdditionalContentIsAvailable(unsigned int) const;
    bool GetAdditionalContentIsDownloaded(unsigned int) const;
    bool DeleteAdditionalContent(unsigned int);
    const char *GetAdditionalContentDataPrefix(unsigned int) const;
    bool SetUserFromController(BSInputDevice *);
    void ResumeDeferredSignOut();
};   // 0xe8
