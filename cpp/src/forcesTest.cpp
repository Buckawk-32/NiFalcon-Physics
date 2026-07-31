#include "falconWrapper.h"
#include <falcon/core/FalconDevice.h>
#include <memory>

using namespace libnifalcon;
using namespace std;


int main () {
    auto dev = std::make_shared<FalconDevice>();
    FalconWrapper test(dev);
    test.runInitFullTest();
}
