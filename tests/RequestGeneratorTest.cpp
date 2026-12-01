// Manual smoke test for PR 8 seeded traffic generation.
// Build separately because it has its own main():
//   g++ -std=c++17 -Wall -Wextra -Iinclude src/RequestGenerator.cpp src/FloorUtils.cpp src/RequestInput.cpp tests/RequestGeneratorTest.cpp -o request_generator_test
#include <iostream>
#include <string>

#include "Constants.h"
#include "RequestGenerator.h"
#include "RequestInput.h"

namespace {

using namespace LiftLogic;

bool check(bool condition, const std::string& label) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << label << "\n";
    return condition;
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

bool allValid(const PassengerRequest requests[], int count) {
    for (int i = 0; i < count; ++i) {
        if (!isValidRequest(requests[i].pickupFloor, requests[i].destinationFloor,
                            requests[i].arrivalTime)) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    bool ok = true;

    // Same seed + pattern + count must replay exactly.
    PassengerRequest first[MAX_REQUESTS];
    PassengerRequest second[MAX_REQUESTS];
    int firstCount = 0;
    int secondCount = 0;
    generateRequests(first, firstCount, 10, 42, TrafficPattern::MorningPeak);
    generateRequests(second, secondCount, 10, 42, TrafficPattern::MorningPeak);

    ok = check(firstCount == 10 && secondCount == 10,
               "generator appends the requested count") && ok;

    bool replay = firstCount == secondCount;
    for (int i = 0; replay && i < firstCount; ++i) {
        replay = sameRequest(first[i], second[i]);
    }
    ok = check(replay, "seed 42 + MorningPeak + 10 replays identical requests") && ok;
    ok = check(allValid(first, firstCount) && allValid(second, secondCount),
               "generated requests satisfy isValidRequest") && ok;

    bool increasing = true;
    bool boundedStep = true;
    for (int i = 1; i < firstCount; ++i) {
        const int step = first[i].arrivalTime - first[i - 1].arrivalTime;
        increasing = increasing && step > 0;
        boundedStep = boundedStep && step >= 1 && step <= 4;
    }
    ok = check(increasing && boundedStep,
               "MorningPeak arrival steps stay within +1..+4") && ok;

    // Both other patterns are selectable and still produce valid requests.
    PassengerRequest randomRequests[MAX_REQUESTS];
    int randomCount = 0;
    generateRequests(randomRequests, randomCount, 10, 7, TrafficPattern::Random);
    ok = check(randomCount == 10 && allValid(randomRequests, randomCount),
               "Random pattern produces valid requests") && ok;

    bool randomStepOk = true;
    for (int i = 1; i < randomCount; ++i) {
        const int step = randomRequests[i].arrivalTime
                       - randomRequests[i - 1].arrivalTime;
        randomStepOk = randomStepOk && step >= 0 && step <= 3;
    }
    ok = check(randomStepOk, "Random arrival steps stay within +0..+3") && ok;

    PassengerRequest classRequests[MAX_REQUESTS];
    int classCount = 0;
    generateRequests(classRequests, classCount, 10, 7, TrafficPattern::ClassChangeover);
    ok = check(classCount == 10 && allValid(classRequests, classCount),
               "ClassChangeover pattern produces valid requests") && ok;

    bool classStepOk = true;
    for (int i = 1; i < classCount; ++i) {
        const int step = classRequests[i].arrivalTime
                       - classRequests[i - 1].arrivalTime;
        classStepOk = classStepOk && step >= 0 && step <= 2;
    }
    ok = check(classStepOk, "ClassChangeover arrival steps stay within +0..+2") && ok;

    // Overflow guard: never write past MAX_REQUESTS. Pre-fill the two free
    // slots with a request that is already stored, then ask for ten more.
    PassengerRequest bounded[MAX_REQUESTS];
    int boundedCount = MAX_REQUESTS - 2;
    for (int i = 0; i < boundedCount; ++i) {
        bounded[i].id = i + 1;
        bounded[i].pickupFloor = 0;
        bounded[i].destinationFloor = 1;
        bounded[i].arrivalTime = i;
    }
    generateRequests(bounded, boundedCount, 10, 1, TrafficPattern::Random);
    ok = check(boundedCount == MAX_REQUESTS && allValid(bounded, boundedCount),
               "generator stops at MAX_REQUESTS") && ok;

    printRequests(first, firstCount);

    std::cout << (ok ? "PASS: seeded generator is reproducible and valid.\n"
                     : "FAIL: generator check failed.\n");
    return ok ? 0 : 1;
}
