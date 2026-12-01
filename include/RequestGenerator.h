#ifndef LIFTLOGIC_REQUEST_GENERATOR_H
#define LIFTLOGIC_REQUEST_GENERATOR_H

#include "PassengerRequest.h"

namespace LiftLogic {

enum class TrafficPattern { Random, MorningPeak, ClassChangeover };

// Appends up to `count` generated requests. The same seed, pattern, and count
// always produce the same requests. Never writes past MAX_REQUESTS.
void generateRequests(PassengerRequest requests[], int& requestCount,
                      int count, int seed, TrafficPattern pattern);

// Prints the three selectable traffic patterns for menu option 3.
void printTrafficPatternMenu();

} // namespace LiftLogic

#endif // LIFTLOGIC_REQUEST_GENERATOR_H
