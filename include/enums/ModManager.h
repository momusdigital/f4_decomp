// ModManager
// src: PC_PDB_2019
#pragma once

namespace ModManager
{
    enum ASYNC_REQUEST_TYPE : unsigned int
    {
        ART_NONE,
        ART_DEV_LOGIN,
        ART_LINKED_LOGIN,
        ART_LINK_1ST_PARTY_TO_BNET,
        ART_STANDARD_LOGIN,
        ART_SUBSCRIBE,
        ART_UNSUBSCRIBE,
        ART_FOLLOW,
        ART_UNFOLLOW,
        ART_RATE,
        ART_REPORT,
        ART_DOWNLOAD,
        ART_SEARCH,
        ART_RETRIEVE_EULA,
        ART_CREATE_QUICK_ACCT,
        ART_CATEGORY_REFRESH,
        ART_GET_DOWNLOADED_MOD_INFO,
        ART_GET_DETAILS,
        ART_GET_DEPENDENCIES,
        ART_DOWNLOAD_THUMBNAIL,
        ART_DOWNLOAD_DETAILED_IMAGE,
        ART_GET_LEGAL_DOCS,
        ART_ACCEPT_LEGAL_DOC,
        ART_GET_BLACKLIST,
        ART_GET_EMAIL,
    };
}
