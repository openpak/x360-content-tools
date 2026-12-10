#ifndef XEKEYS_H
#define XEKEYS_H

#include "winnames.h"
#include "XeCrypt.h"
#include "IO/FileIO.h"

#include <iostream>

#include "XboxInternals_global.h"

enum XeKeysRsaKeys
{
    PIRSKey = 0,
    LIVEKey = 1,
    DeviceKey = 2,
    UnknownKey = 3
};

class XBOXINTERNALSSHARED_EXPORT XeKeys
{
public:
    static bool VerifyRSASignature(XeKeysRsaKeys key, BYTE *pbMessage, DWORD cbMessage,
            BYTE *signature);

};

#endif
