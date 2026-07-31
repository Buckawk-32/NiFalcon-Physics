#include "falconWrapper.h"
#include <cstdint>
#include <falcon/core/FalconDevice.h>
#include <falcon/firmware/FalconFirmwareNovintSDK.h>
#include "falcon/util/FalconFirmwareBinaryNvent.h"
#include <iostream>
#include <memory>


using namespace std;
using namespace libnifalcon;


FalconWrapper::FalconWrapper(const std::shared_ptr<FalconDevice>& dev) : m_dev(dev) {
    cout << "\n    Running Intial Setup \n" << endl;
    setFirmwareType();
    findFalcons();
    loadFalconsFirmware();
}

FalconWrapper::~FalconWrapper() {
    cout << "\n    Quitting Intial Setup\n"  << endl;
}


bool FalconWrapper::getIntialSetupComplete() {
    return isIntialSetupComplete;
}


void FalconWrapper::setFirmwareType() {
    m_dev->setFalconFirmware<FalconFirmwareNovintSDK>();
    m_firmware = m_dev->getFalconFirmware();
}

void FalconWrapper::findFalcons() {
    if (!m_dev->getDeviceCount(falconCount)) {
        cout << "Couldn't Get Device Count..." << endl;
        cout << "Quitting" << endl;
        return;
    }

    cout << "Falcons: " << falconCount << endl;
}


void FalconWrapper::loadFalconsFirmware() {
    if (falconCount == 0) {
        cout << "No Falcons Found..." << endl;
        cout << "Quitting" << endl;
        return;
    }


    for (unsigned int falconIndex = 0; falconIndex < falconCount; ++falconIndex) {
        cout << "Opening Falcon " << falconIndex + 1 << endl;

        if (!m_dev->open(falconIndex)) {
            cout << "Couldn't Open Falcon " << falconIndex + 1 << endl;
            cout << "Error Code - " << m_dev->getErrorCode() << endl;
            continue;
        }

        cout << "Loading Falcon " << falconIndex + 1 << endl;
        if (!m_firmware->isFirmwareLoaded()) {
            for (int i = 0; i < 20; ++i) {
                if (m_firmware->loadFirmware(
                    false,
                    NOVINT_FALCON_NVENT_FIRMWARE_SIZE,
                    const_cast<uint8_t*>(NOVINT_FALCON_NVENT_FIRMWARE)
                )) {
                    cout << "Falcon " << falconIndex + 1 << ": Firmware Loaded Succesfully..." << endl;
                    break;
                } else {
                    cout << "Falcon " << falconIndex + 1 << ": Loading Firmware Failed..." << endl;
                }
            }
            
            if (!m_firmware->isFirmwareLoaded()) {
                cout << "Falcon " << falconIndex + 1 << ": Couldn't load Firmware..." << endl;
                return;
            }
        } else {
            cout << "Falcon " << falconIndex + 1 << ": Firmware Already Loaded..." << endl;
        }
    }

    isIntialSetupComplete = true;
}
