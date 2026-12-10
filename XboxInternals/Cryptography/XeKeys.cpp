#include "XeKeys.h"
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

static bool loadModulus(const char *fileName, const char *envHexName, BYTE out[0x100])
{
    if (const char *raw = std::getenv(envHexName))
    {
        std::string hex;
        for (const char *p = raw; *p; ++p)
            if (std::isxdigit(static_cast<unsigned char>(*p)))
                hex.push_back(*p);
        if (hex.size() == 0x200)
        {
            for (size_t i = 0; i < 0x100; ++i)
                out[i] = static_cast<BYTE>(std::strtoul(hex.substr(i * 2, 2).c_str(), nullptr, 16));
            return true;
        }
    }
    if (const char *dir = std::getenv("X360_XEKEYS_DIR"))
    {
        std::ifstream f(std::string(dir) + "/" + fileName, std::ios::binary);
        if (f.read(reinterpret_cast<char*>(out), 0x100) && f.gcount() == 0x100)
            return true;
    }
    return false;
}

bool XeKeys::VerifyRSASignature(XeKeysRsaKeys key, BYTE *pbMessage, DWORD cbMessage,
        BYTE *signature)
{
    BYTE modulus1[0x100] = {0};
    BYTE modulus2[0x100] = {0};
    DWORD exponent1 = 0, exponent2 = 0;
    bool has2 = false;

    switch (key)
    {
        case PIRSKey:
            if (!loadModulus("pirs_modulus_1.bin", "X360_PIRS_MODULUS_1", modulus1)) return false;
            exponent1 = 3;
            break;
        case LIVEKey:
            if (!loadModulus("live_modulus_1.bin", "X360_LIVE_MODULUS_1", modulus1)) return false;
            has2 = loadModulus("live_device_modulus.bin", "X360_LIVE_DEVICE_MODULUS", modulus2);
            exponent1 = 0x10001;
            exponent2 = 3;
            break;
        case DeviceKey:
            if (!loadModulus("device_modulus_1.bin", "X360_DEVICE_MODULUS_1", modulus1)) return false;
            has2 = loadModulus("live_device_modulus.bin", "X360_LIVE_DEVICE_MODULUS", modulus2);
            exponent1 = exponent2 = 3;
            break;
        case UnknownKey:
            if (!loadModulus("unknown_modulus_1.bin", "X360_UNKNOWN_MODULUS_1", modulus1)) return false;
            has2 = loadModulus("unknown_modulus_2.bin", "X360_UNKNOWN_MODULUS_2", modulus2);
            exponent1 = exponent2 = 3;
            break;
        default:
            throw std::string("XeKeys: Invalid key.\n");
    }

    for (int i = 0; i < 0x20; i++)
        FileIO::ReverseGenericArray(&signature[i * 8], 1, 8);
    XeCrypt::BnQw_SwapDwQwLeBe(signature, 0x100);

    bool key1 = XeCrypt::Pkcs1Verify(pbMessage, cbMessage, signature, 0x100, exponent1, modulus1);
    if (key1 || key == PIRSKey || !has2)
        return key1;

    return XeCrypt::Pkcs1Verify(pbMessage, cbMessage, signature, 0x100, exponent2, modulus2);
}
