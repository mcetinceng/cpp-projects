#ifndef PLANNER_H
#define PLANNER_H

#include "Yard.h"
#include "MoveList.h"

void planRookie(const Yard &start, MoveList &plan);
void planGreedy(const Yard &start, MoveList &plan);
void planTrain(const Yard &start, MoveList &plan);

#endif
