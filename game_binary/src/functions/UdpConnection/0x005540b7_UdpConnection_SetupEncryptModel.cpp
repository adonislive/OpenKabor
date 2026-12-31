// 0x005540b7 UdpConnection::SetupEncryptModel
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)
#include "UdpConnection.h"

// 0x005540b7
void UdpLibrary::UdpConnection::SetupEncryptModel()
{
    int i = 0;
    mEncryptExpansionBytes = 0;
    do {
        switch (mEncryptMethod[i]) {
        case 0:   // none
            mDecryptFunction[i] = &UdpLibrary::UdpConnection::DecryptNone;   // 0x00553eca
            mEncryptFunction[i] = &UdpLibrary::UdpConnection::EncryptNone;   // 0x00553eca
            break;
        case 1:   // user supplied
            mDecryptFunction[i] = &UdpLibrary::UdpConnection::DecryptUserSupplied;   // 0x00553f0a
            mEncryptFunction[i] = &UdpLibrary::UdpConnection::EncryptUserSupplied;   // 0x00553ee5
            mEncryptExpansionBytes += mUdpManager->mParams.userSuppliedEncryptExpansionBytes;
            break;
        case 2:   // user supplied 2
            mDecryptFunction[i] = &UdpLibrary::UdpConnection::DecryptUserSupplied2;   // 0x00553f54
            mEncryptFunction[i] = &UdpLibrary::UdpConnection::EncryptUserSupplied2;   // 0x00553f2f
            mEncryptExpansionBytes += mUdpManager->mParams.userSuppliedEncryptExpansionBytes2;
            break;
        case 3:   // xor buffer, built once from mEncryptCode
            mDecryptFunction[i] = &UdpLibrary::UdpConnection::DecryptXorBuffer;   // 0x00553fcf
            mEncryptFunction[i] = &UdpLibrary::UdpConnection::EncryptXorBuffer;   // 0x00553f79
            if (mEncryptXorBuffer == 0) {
                int bufferSize = ((mUdpManager->mParams.maxRawPacketSize + 1) / 4) << 2;
                unsigned char* tmp = (unsigned char*)::operator new(bufferSize);  // 0x005c675d
                mEncryptXorBuffer = (char*)tmp;
                int encryptionSeed = mEncryptCode;
                unsigned char* encryptionBuffer = tmp;
                if (bufferSize > 0) {
                    do {
                        unsigned char encryptionByte = UdpLibrary::UdpMisc::Random(&encryptionSeed);
                        unsigned char* next = encryptionBuffer + 1;
                        *encryptionBuffer = encryptionByte;
                        encryptionBuffer = next;
                        bufferSize = bufferSize - 1;
                    } while (bufferSize != 0);
                }
            }
            break;
        case 4:   // xor
            mDecryptFunction[i] = &UdpLibrary::UdpConnection::DecryptXor;   // 0x0055406f
            mEncryptFunction[i] = &UdpLibrary::UdpConnection::EncryptXor;   // 0x0055402d
            break;
        }
        i++;
    } while (i < 2);
}
