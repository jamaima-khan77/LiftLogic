// Manual smoke test for PR 8 what-if runner.
// Build separately because it has its own main():
//   g++ -std=c++17 -Wall -Wextra -Iinclude src/Comparison.cpp src/Dispatch.cpp src/FloorUtils.cpp src/Metrics.cpp src/Simulation.cpp src/WhatIf.cpp tests/WhatIfTest.cpp -o whatif_test
#include <iostream>
#include <sstream>
#include <string>

#include "Constants.h"
#include "Dispatch.h"
#include "SimulationResult.h"
#include "WhatIf.h"

namespace {

using namespace LiftLogic;

bool check(bool condition, const std::string& label) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << label << "\n";
    return condition;
}

PassengerRequest makeRequest(int id, int pickup, int destination, int arrival) {
    PassengerRequest request;
    request.id = id;
    request.pickupFloor = pickup;
    request.destinationFloor = destination;
    request.arrivalTime = arrival;
    request.assignedElevatorId = -1;
    request.pickupTime = -1;
    request.waitingTime = -1;
    return request;
}

bool sameRequest(const PassengerRequest& left, const PassengerRequest& right) {
    return left.id == right.id
        && left.pickupFloor == right.pickupFloor
        && left.destinationFloor == right.destinationFloor
        && left.arrivalTime == right.arrivalTime
        && left.assignedElevatorId == right.assignedElevatorId
        && left.pickupTime == right.pickupTime
        && left.waitingTime == right.waitingTime;
}

int countRows(const std::string& table) {
    std::istringstream lines(table);
    std::string line;
    int rows = 0;
    while (std::getline(lines, line)) {
        if (line.rfind("1 ", 0) == 0 || line.rfind("2 ", 0) == 0
            || line.rfind("3 ", 0) == 0) {
            ++rows;
        }
    }
    return rows;
}

} // namespace

int main() {
    const PassengerRequest original[5] = {
        makeRequest(1, 0, 3, 0),
        makeRequest(2, 2, -1, 2),
        makeRequest(3, -1, 5, 1),
        makeRequest(4, 4, 0, 3),
        makeRequest(5, 1, 5, 5)};

    PassengerRequest snapshot[5];
    for (int i = 0; i < 5; ++i) {
        snapshot[i] = original[i];
    }

    SimulationResult results[3];
    runWhatIf(original, 5, DispatchStrategy::LiftLogicHeuristic, results);

    bool ok = true;
    ok = check(results[0].strategyName == "1" && results[1].strategyName == "2"
               && results[2].strategyName == "3",
               "what-if rows are labelled 1, 2, and 3") && ok;
    ok = check(results[0].passengersServed == 5
               && results[1].passengersServed == 5
               && results[2].passengersServed == 5,
               "all elevator counts serve the same five requests") && ok;

    bool unchanged = true;
    for (int i = 0; i < 5; ++i) {
        unchanged = unchanged && sameRequest(original[i], snapshot[i]);
    }
    ok = check(unchanged, "stored requests are unchanged by what-if") && ok;

    std::ostringstream captured;
    std::streambuf* previous = std::cout.rdbuf(captured.rdbuf());
    printWhatIfTable(results, 3);
    std::cout.rdbuf(previous);
    const std::string table = captured.str();

    ok = check(table.find("Elevators") != std::string::npos
               && countRows(table) == 3,
               "what-if table prints the header and three rows") && ok;

    std::cout << table;
    std::cout << (ok ? "PASS: what-if mode compares 1, 2, and 3 elevators fairly.\n"
                     : "FAIL: what-if check failed.\n");
    return ok ? 0 : 1;
}
