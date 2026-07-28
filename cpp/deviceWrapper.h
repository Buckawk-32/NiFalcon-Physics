#ifndef DEVICEWRAPPER_H
#define DEVICEWRAPPER_H

#include "falcon/core/FalconDevice.h"
#include "falcon/firmware/FalconFirmwareNovintSDK.h"
#include "physicsWrapper.h"
#include <array>
#include <cstddef>
#include <falcon/core/FalconCore.h>
#include <falcon/core/FalconFirmware.h>
#include <falcon/core/FalconKinematic.h>
#include <iostream>
#include <memory>



class DeviceWrapper {
    private:
        std::shared_ptr<libnifalcon::FalconDevice> m_dev;
        std::shared_ptr<libnifalcon::FalconFirmware> m_firmware;
        std::shared_ptr<libnifalcon::FalconKinematic> m_kinematic;

        // PhysicsWrapper m_physics;

        unsigned int falconCount;
        std::array<int, 8> falconLEDs = {0, 2, 4, 6, 8, 10, 12, 14};

        bool isIntialSetupComplete = false;

    public:
        DeviceWrapper(const std::shared_ptr<libnifalcon::FalconDevice>& dev);
        ~DeviceWrapper();

        void setFirmwareType();
        void findFalcons();
        void loadFalconsFirmware();

        void runLEDTest();
        void runKinematicLoopTest();
        void runFullTest();
        void runForceTest(); 
};


 #endif // !DEVICEWRAPPER_H
