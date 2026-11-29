#ifndef LIFTLOGIC_ELEVATOR_H
#define LIFTLOGIC_ELEVATOR_H

#include "Constants.h"

namespace LiftLogic {

struct Elevator {
    int id = 0;                     // 1-based display id.
    int lastPlannedFloor = 0;       // Ground by default.
    int freeAtTime = 0;             // Simulation time when elevator becomes free.
    int queueRequestIndices[MAX_REQUESTS] = {};
    int queueSize = 0;
    int totalMovement = 0;          // Total floors travelled.
    int passengersServed = 0;
};

} // namespace LiftLogic

#endif // LIFTLOGIC_ELEVATOR_H
