#ifndef LIFTLOGIC_CONSTANTS_H
#define LIFTLOGIC_CONSTANTS_H

namespace LiftLogic {

// Building model: Basement (-1), Ground (0), Floors 1-5.
constexpr int MIN_FLOOR = -1;
constexpr int MAX_FLOOR = 5;
constexpr int FLOOR_COUNT = MAX_FLOOR - MIN_FLOOR + 1; // 7 levels

constexpr int DEFAULT_ELEVATOR_COUNT = 2;
constexpr int MAX_ELEVATOR_COUNT = 3;
constexpr int MAX_REQUESTS = 100;

} // namespace LiftLogic

#endif // LIFTLOGIC_CONSTANTS_H
