#include "deviceWrapper.h"
#include <cstdint>
#include <cstdio>
#include <falcon/core/FalconDevice.h>
#include <falcon/firmware/FalconFirmwareNovintSDK.h>
#include "falcon/util/FalconFirmwareBinaryNvent.h"
#include <iostream>
#include <memory>


using namespace std;
using namespace libnifalcon;


DeviceWrapper::DeviceWrapper(const std::shared_ptr<FalconDevice>& dev) : m_dev(dev) {
    cout << "\n    Running Intial Setup \n" << endl;
    setFirmwareType();
    findFalcons();
    loadFalconsFirmware();
}

DeviceWrapper::~DeviceWrapper() {
    cout << "\n    Quitting Intial Setup\n"  << endl;
}


void DeviceWrapper::setFirmwareType() {
    m_dev->setFalconFirmware<FalconFirmwareNovintSDK>();
    m_firmware = m_dev->getFalconFirmware();
}

void DeviceWrapper::findFalcons() {
    if (!m_dev->getDeviceCount(falconCount)) {
        cout << "Couldn't Get Device Count..." << endl;
        cout << "Quitting" << endl;
        return;
    }

    cout << "Falcons: " << falconCount << endl;
}


void DeviceWrapper::loadFalconsFirmware() {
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
        int i;
        if (!m_firmware->isFirmwareLoaded()) {
            while (true) {
                ++i;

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

                if (i == 20) {
                    cout << "Too Many Tries... Firmware Couldn't Load" << endl;
                    return;
                }
            }
        } else {
            cout << "Falcon " << falconIndex + 1 << ": Firmware Already Loaded..." << endl;
        }
    }

    isIntialSetupComplete = true;
}


void DeviceWrapper::runLEDTest() {
    if (!isIntialSetupComplete) {
        return;
    } else {
        cout << "\n    Running LED Test\n" << endl;

        for (int i = 0; i < falconLEDs.max_size(); ++i) {
            cout << "LED Index: " << falconLEDs[i] << endl;
            m_firmware->setLEDStatus(falconLEDs[i]);

            for (int i = 0; i < 1000;) {
                if (m_firmware->runIOLoop()) ++i;
            }
        }

        m_firmware->setLEDStatus(0);
    }
}


void DeviceWrapper::runKinematicLoopTest() {
    if (!isIntialSetupComplete) {
        return;
    } else {
        cout << "\n    Running Kinematic Test\n" << endl;

        for (int i = 0; i < 10000;) {
            if (m_firmware->runIOLoop()) ++i;
            else continue;

            printf(
                    "Loop: %8d | Encoder 1: %5d | Encoder 2: %5d | Encoder 3: %5d \n",
                    i,
                    m_firmware->getEncoderValues()[0],
                    m_firmware->getEncoderValues()[1],
                    m_firmware->getEncoderValues()[2]
                  );
        }
    }
}


void DeviceWrapper::runForceTest() {
    if (!isIntialSetupComplete) {
        return;
    } else {
        cout << "\n    Running Force Test\n" << endl;




    }




}

void DeviceWrapper::runFullTest() {
    if (!isIntialSetupComplete) {
        return; 
    } else {
        cout << "\n    Running Full Test\n" << endl;

        for (int ledIndex = 0; ledIndex < falconLEDs.max_size(); ++ledIndex) {
            m_firmware->setLEDStatus(falconLEDs[ledIndex]);

            for (int kinematicLoop = 0; kinematicLoop < 1000;) {
                if (m_firmware->runIOLoop()) ++kinematicLoop;
                else continue;

                printf(
                    "LED Index: %d | Loop: %8d | Encoder 1: %5d | Encoder 2: %5d | Encoder 3: %5d \n",
                    ledIndex,
                    ledIndex*1000 + kinematicLoop,
                    m_firmware->getEncoderValues()[0],
                    m_firmware->getEncoderValues()[1],
                    m_firmware->getEncoderValues()[2]
                );
            }
        }
    }
}




#ifdef DEBUG
int main () {
    std::cout << "\n    DEBUG Mode\n" << endl;

    auto debugDev = std::make_shared<FalconDevice>();
    DeviceWrapper testSetup(debugDev);
    // testSetup.runLEDTest();
    // testSetup.runKinematicLoopTest();
    testSetup.runFullTest();

    return 0;
}
#endif // DEBUG
