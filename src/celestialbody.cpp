#include "celestialbody.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

const double PI = std::acos(-1.0); 

CelestialBody::CelestialBody(PlanetData* data) 
    : dataPtr(data), 
      currentAngle(data->initialAngle), 
      currentDistance(data->semiMajorAxis) 
{
    std::srand(std::time(0)); 
}

void CelestialBody::updatePosition(double timeStepDays) {
    if (!dataPtr || dataPtr->isSun) {
        return;
    }

    double meanMotion = (2.0 * PI) / dataPtr->periodDays;
    double meanAnomaly = meanMotion * timeStepDays; 

    double eccentric = dataPtr->eccentricity;
    double trueAnomaly = meanAnomaly + 2 * eccentric * std::sin(meanAnomaly);

    currentDistance = dataPtr->semiMajorAxis * (1.0 - eccentric * eccentric) / 
                      (1.0 + eccentric * std::cos(trueAnomaly));
    
    currentAngle += meanAnomaly;
    
    while (currentAngle >= 2.0 * PI) {
        currentAngle -= 2.0 * PI;
    }
}