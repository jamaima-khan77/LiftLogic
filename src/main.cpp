#include <iostream>
#include <limits>
#include <string>

#include "Constants.h"
#include "Dispatch.h"
#include "Elevator.h"
#include "FloorUtils.h"
#include "PassengerRequest.h"
#include "RequestInput.h"
#include "Simulation.h"
#include "SimulationResult.h"

namespace {

void printHeader() {
    std::cout << "==============================\n";
    std::cout << " LIFTLOGIC - ELEVATOR DISPATCH\n";
    std::cout << "==============================\n";
}

void printMenu() {
    std::cout << "1. Start new simulation\n";
    std::cout << "2. Enter passenger requests\n";
    std::cout << "3. Generate requests (random / morning peak / class change)\n";
    std::cout << "4. Select dispatch strategy\n";
    std::cout << "5. Run simulation and view elevator status\n";
    std::cout << "6. Compare strategies\n";
    std::cout << "7. What-if: 1, 2 or 3 elevators\n";
    std::cout << "8. Save report\n";
    std::cout << "9. Load previous report\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

void printScaffoldStatus(const LiftLogic::Elevator elevators[], int elevatorCount) {
    std::cout << "\n[PR 1 Scaffold] Core model initialized.\n";
    std::cout << "Building floors: B, G, 1, 2, 3, 4, 5\n";
    std::cout << "Elevators configured: " << elevatorCount << "\n";
    for (int i = 0; i < elevatorCount; ++i) {
        const LiftLogic::Elevator* e = &elevators[i]; // Pointer access for viva/demo clarity.
        std::cout << "  Elevator " << e->id
                  << " | last floor: " << LiftLogic::floorLabel(e->lastPlannedFloor)
                  << " | free at: " << e->freeAtTime
                  << " | served: " << e->passengersServed << "\n";
    }
    std::cout << "Dispatch/simulation/report features are planned in PR 3-9.\n\n";
}

void printNotImplemented(const std::string& feature) {
    std::cout << "\n[Not implemented yet] " << feature
              << " is planned in upcoming PRs.\n\n";
}

} // namespace

int main() {
    LiftLogic::Elevator elevators[LiftLogic::MAX_ELEVATOR_COUNT];
    for (int i = 0; i < LiftLogic::MAX_ELEVATOR_COUNT; ++i) {
        elevators[i].id = i + 1;
        elevators[i].lastPlannedFloor = 0; // Ground floor.
        elevators[i].freeAtTime = 0;
        elevators[i].queueSize = 0;
        elevators[i].totalMovement = 0;
        elevators[i].passengersServed = 0;
    }

    LiftLogic::PassengerRequest requests[LiftLogic::MAX_REQUESTS];
    int requestCount = 0;
    LiftLogic::SimulationResult results[3];
    (void)results; // Unused until results formatting in PR 3.

    bool running = true;
    while (running) {
        printHeader();
        printMenu();

        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::string badInput;
            std::getline(std::cin, badInput);
            std::cout << "\nInvalid input. Please enter a menu number.\n\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                printScaffoldStatus(elevators, LiftLogic::DEFAULT_ELEVATOR_COUNT);
                break;
            case 2:
                LiftLogic::enterRequests(requests, requestCount);
                break;
            case 3:
                printNotImplemented("Random request generation");
                break;
            case 4:
                printNotImplemented("Dispatch strategy selection");
                break;
            case 5: {
                if (requestCount <= 0) {
                    std::cout << "\nNo requests stored. Use option 2 first.\n\n";
                    break;
                }

                // PR 5 works on copies: the stored manual requests and the
                // scaffold elevators are never modified by a simulation run.
                LiftLogic::PassengerRequest workingRequests[LiftLogic::MAX_REQUESTS];
                for (int i = 0; i < requestCount; ++i) {
                    workingRequests[i] = requests[i];
                    workingRequests[i].assignedElevatorId = -1;
                    workingRequests[i].pickupTime = -1;
                    workingRequests[i].waitingTime = -1;
                }

                LiftLogic::Elevator workingElevators[LiftLogic::MAX_ELEVATOR_COUNT];
                for (int i = 0; i < LiftLogic::DEFAULT_ELEVATOR_COUNT; ++i) {
                    workingElevators[i] = elevators[i];
                    workingElevators[i].queueSize = 0;
                    workingElevators[i].freeAtTime = 0;
                    workingElevators[i].lastPlannedFloor = 0;
                    workingElevators[i].totalMovement = 0;
                    workingElevators[i].passengersServed = 0;
                }

                // Strategy selection is refined in PR 7; Round-robin gives a
                // deterministic end-to-end run for this PR.
                LiftLogic::assignRequests(
                    workingRequests, requestCount, workingElevators,
                    LiftLogic::DEFAULT_ELEVATOR_COUNT,
                    LiftLogic::DispatchStrategy::RoundRobin);
                LiftLogic::runSimulation(
                    workingRequests, requestCount, workingElevators,
                    LiftLogic::DEFAULT_ELEVATOR_COUNT);

                std::cout << "\nSimulation strategy: Round-robin\n";
                LiftLogic::printElevatorStatus(
                    workingElevators, LiftLogic::DEFAULT_ELEVATOR_COUNT);
                LiftLogic::printShaftSnapshot(
                    workingElevators, LiftLogic::DEFAULT_ELEVATOR_COUNT,
                    workingRequests, requestCount, 0);

                int finalTime = 0;
                for (int i = 0; i < LiftLogic::DEFAULT_ELEVATOR_COUNT; ++i) {
                    if (workingElevators[i].freeAtTime > finalTime) {
                        finalTime = workingElevators[i].freeAtTime;
                    }
                }
                LiftLogic::printShaftSnapshot(
                    workingElevators, LiftLogic::DEFAULT_ELEVATOR_COUNT,
                    workingRequests, requestCount, finalTime);
                break;
            }
            case 6:
                printNotImplemented("Strategy comparison");
                break;
            case 7:
                printNotImplemented("What-if elevator count mode");
                break;
            case 8:
                printNotImplemented("Save report");
                break;
            case 9:
                printNotImplemented("Load previous report");
                break;
            case 0:
                running = false;
                std::cout << "Exiting LiftLogic. Goodbye.\n";
                break;
            default:
                std::cout << "\nPlease choose a valid option (0-9).\n\n";
                break;
        }
    }

    return 0;
}
