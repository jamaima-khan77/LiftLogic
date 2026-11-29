#ifndef LIFTLOGIC_SIMULATION_RESULT_H
#define LIFTLOGIC_SIMULATION_RESULT_H

#include <string>

namespace LiftLogic {

struct SimulationResult {
    std::string strategyName;
    double averageWait = 0.0;
    int maxWait = 0;
    int totalMovement = 0;
    int passengersServed = 0;
};

} // namespace LiftLogic

#endif // LIFTLOGIC_SIMULATION_RESULT_H
