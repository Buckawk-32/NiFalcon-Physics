#include "../falconWrapper.h"
#include "falcon/core/FalconDevice.h"
#include <memory>

using namespace libnifalcon;
using namespace std;

int main() {
    cout << "\n    Init Setup Test -> Full (LED + Logging)\n" << endl;

    auto debugDev = make_shared<FalconDevice>();
    FalconWrapper testSetup(debugDev);

   if (testSetup.getIntialSetupComplete()) {
        testSetup.runInitFullTest();
        return 0;
    } else {
        return 0;
    }
}
