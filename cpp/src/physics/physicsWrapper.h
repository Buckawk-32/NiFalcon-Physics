#ifndef PHYSICSWRAPPER_H
#define PHYSICSWRAPPER_H

#include <falcon/core/FalconDevice.h>
#include <memory>

class PhysicsWrapper {
    private:
        double currentPosition[3];
        double nextPosition[3];

        
        
    public:
        PhysicsWrapper();
        ~PhysicsWrapper();
};





#endif // !PHYSICSWRAPPER_H
