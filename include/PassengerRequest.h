#ifndef LIFTLOGIC_PASSENGER_REQUEST_H
#define LIFTLOGIC_PASSENGER_REQUEST_H

namespace LiftLogic {

struct PassengerRequest {
    int id = 0;
    int pickupFloor = 0;
    int destinationFloor = 0;
    int arrivalTime = 0;
    int assignedElevatorId = -1; // -1 means unassigned.
    int pickupTime = -1;         // -1 means not picked up yet.
    int waitingTime = -1;        // pickupTime - arrivalTime.
};

} // namespace LiftLogic

#endif // LIFTLOGIC_PASSENGER_REQUEST_H
