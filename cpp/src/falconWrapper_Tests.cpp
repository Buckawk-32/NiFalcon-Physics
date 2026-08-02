#include "falconWrapper.h"
#include <falcon/core/FalconDevice.h>

using namespace libnifalcon;
using namespace std;


void FalconWrapper::runInitLEDTest() {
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


void FalconWrapper::runInitKinematicLoopTest() {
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


void FalconWrapper::runInitForceTest() {
    if (!isIntialSetupComplete) {
        return;
    } else {
        cout << "\n    Running Force Test\n" << endl;




    }




}

void FalconWrapper::runInitFullTest() {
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
