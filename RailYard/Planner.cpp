#include "Planner.h"


// Makes a move on the working copy of the yard and writes it into the plan.
static void go(Yard &yard, MoveList &plan, int from, int to)
{
    yard.move(from, to);
    plan.add(from, to);
}

// ---------------------------------------------------------------- Rookie

// The first siding with room that is not 'except' (0 if there is none).
static int sidingWithRoom(const Yard &yard, int except)
{
    for (int s = 1; s <= yard.getNumSidings(); ++s)
        if (s != except && yard.getSiding(s).size() < yard.getSidingCapacity())
            return s;
    return 0;
}

//  1. Park the whole train: every wagon goes from A to the first siding that has room.
//  2. Dig the wagons out in order: move the wagons above the next wagon to other
//     sidings, then send the next wagon to D.
// Step 2 cannot get stuck in a League yard.
void planRookie(const Yard &start, MoveList &plan)
{
    Yard yard = start; // work on a copy

    while (!yard.getArrival().isEmpty())
        go(yard, plan, TRACK_A, sidingWithRoom(yard, 0));

    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int home = 0; // the siding that holds the next wagon
        for (int s = 1; s <= yard.getNumSidings() && home == 0; ++s)
            if (yard.getSiding(s).indexOf(next) != -1)
                home = s;

        int above = yard.getSiding(home).size() - 1 - yard.getSiding(home).indexOf(next);
        for (int i = 0; i < above; ++i)
            go(yard, plan, home, sidingWithRoom(yard, home));
        go(yard, plan, home, TRACK_D);
    }
}

// ---------------------------------------------------------------- Greedy

void planGreedy(const Yard &start, MoveList &plan)
{
    Yard yard = start;
    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int top = 0;
        if (yard.getArrival().peek(top) && top == next)
        {
            go(yard, plan, TRACK_A, TRACK_D);
            continue;
        }
        bool isTop = false;
        for (int i = 1; i <= yard.getNumSidings(); ++i)
        {
            
            if (yard.getSiding(i).peek(top) && top == next)
            {
                go(yard, plan, i, TRACK_D);
                isTop = true;
                break;
            }
        }
        if (isTop)
        {
            continue;
        }
        
        int track_Of_Next = TRACK_A;
        int before_Next = 0;

        if (yard.getArrival().indexOf(next) != -1)
        {
            track_Of_Next = TRACK_A;
            yard.getArrival().peek(before_Next);
        }
        else
        {
            for (int j = 1; j<= yard.getNumSidings(); ++j)
            {
                if (yard.getSiding(j).indexOf(next) != -1)
                {
                    track_Of_Next = j;
                    yard.getSiding(j).peek(before_Next);
                    break;
                }
            }
        }

        int best_Siding = -1;
        int best_SidingTop = 0;
        int firstEmpty = -1;
        int smallestBig = -1;
        int smallestBigTop = 0;

        for (int k = 1; k <= yard.getNumSidings(); ++k)
        {
            if (k == track_Of_Next) {continue;}
            if (yard.getSiding(k).size() >= yard.getSidingCapacity()){continue;}
            int top = 0;
            if (!yard.getSiding(k).peek(top))
            {
                if (firstEmpty == -1){
                    firstEmpty = k;
                }
            }
            else if (top > before_Next)
            {
                if (best_Siding == -1 || top < best_SidingTop)
                {
                    best_Siding = k;
                    best_SidingTop = top;
                }
            }
            else
            {
                if (smallestBig == -1 || top > smallestBigTop)
                {
                    smallestBig = k;
                    smallestBigTop = top;
                }
            }
        }

        int destiny = -1;
        if (best_Siding != -1){
            destiny = best_Siding;
        }
        else if (firstEmpty != -1){
            destiny = firstEmpty;
        }
        else{
            destiny = smallestBig;
        }
        go(yard, plan, track_Of_Next, destiny);
        
    }
}

// ---------------------------------------------------------------- Planner
static void mainLine(const Yard &start, MoveList &plan)
{
    Yard yard = start;
    while (!yard.isAssembled())
    {
        int next = yard.nextWagon();
        int top = 0;
        if (yard.getArrival().peek(top) && top == next)
        {
            go(yard, plan, TRACK_A, TRACK_D);
            continue;
        }
        bool isTop = false;
        for (int i = 1; i <= yard.getNumSidings(); ++i)
        {
            
            if (yard.getSiding(i).peek(top) && top == next)
            {
                go(yard, plan, i, TRACK_D);
                isTop = true;
                break;
            }
        }
        if (isTop)
        {
            continue;
        }
        if (yard.hasTrack(TRACK_L))
        {
            if (yard.getLoop().peek(top) && top == next)
            {
                go(yard, plan, TRACK_L, TRACK_D);
                continue;
            }
            
        }
        
        
        int track_Of_Next = TRACK_A;
        int before_Next = 0;

        if (yard.getArrival().indexOf(next) != -1)
        {
            track_Of_Next = TRACK_A;
            yard.getArrival().peek(before_Next);
        }
        else if (yard.getLoop().indexOf(next) != -1)
        {
            track_Of_Next = TRACK_L;
            yard.getLoop().peek(before_Next);
            
        }
        else
        {
            for (int j = 1; j<= yard.getNumSidings(); ++j)
            {
                if (yard.getSiding(j).indexOf(next) != -1)
                {
                    track_Of_Next = j;
                    yard.getSiding(j).peek(before_Next);
                    break;
                }
            }
        }

        int best_Siding = -1;
        int best_SidingTop = 0;
        int firstEmpty = -1;
        int smallestBig = -1;
        int smallestBigTop = 0;
        int smallestBigMin = 0;

        for (int k = 1; k <= yard.getNumSidings(); ++k)
        {
            if (k == track_Of_Next) {continue;}
            if (yard.getSiding(k).size() >= yard.getSidingCapacity()){continue;}
            int top = 0;
            if (!yard.getSiding(k).peek(top))
            {
                if (firstEmpty == -1){
                    firstEmpty = k;
                }
            }
            else if (top > before_Next)
            {
                if (best_Siding == -1 || top < best_SidingTop)
                {
                    best_Siding = k;
                    best_SidingTop = top;
                }
            }
            else
            {
                int sidingMin = top;
                for (int m = 0; m < yard.getSiding(k).size(); ++m)
                {
                    int val = yard.getSiding(k).get(m);
                    if (val < sidingMin)
                    {
                        sidingMin = val;
                    }
                }

                if (smallestBig == -1 || sidingMin > smallestBigMin)
                {
                    smallestBig = k;
                    smallestBigTop = top;
                    smallestBigMin = sidingMin;
                }
            }
        }
        bool isLoopGood = false;
        int loopBack = 0;
        if (yard.hasTrack(TRACK_L) && track_Of_Next != TRACK_L && yard.getLoop().size() < yard.getLoopCapacity() && (yard.getLoop().size() == 0 || yard.getLoop().get(yard.getLoop().size() - 1) <= before_Next))
        {
            isLoopGood = true;
            if (yard.getLoop().size() > 0)
            {
                loopBack = yard.getLoop().get(yard.getLoop().size() - 1);
            }
            
        }
        

        int destiny = -1;
        if (best_Siding != -1){
            
            if (isLoopGood && yard.getLoop().size() != 0)
            {
                if (best_SidingTop - before_Next <= before_Next - loopBack)
                {
                    destiny = best_Siding;
                }
                else {
                    destiny = TRACK_L;
                }
            }
            else {
                destiny = best_Siding;
            }
            if (destiny == best_Siding && firstEmpty == -1 && !isLoopGood && smallestBig != -1)
            {
                int differenceBTWbad = before_Next - smallestBigTop;
                int wagonsInInterval = 0;

                for (int arrivalIdx = 0; arrivalIdx < yard.getArrival().size(); ++arrivalIdx)
                {
                    int w = yard.getArrival().get(arrivalIdx);
                    if (w > before_Next && w < best_SidingTop)
                    {
                        wagonsInInterval++;
                    }
                }

                if (differenceBTWbad <= 2 && wagonsInInterval >= 3)
                {
                    destiny = smallestBig;
                }
            }
            
        }
        else if (isLoopGood && best_Siding == -1)
        {
            destiny = TRACK_L;
            if (firstEmpty != -1 && yard.getLoop().size() == 0)
            {
                if (before_Next - next < yard.getTrainSize() - before_Next)
                {
                    destiny = TRACK_L;
                }
                else {
                    destiny = firstEmpty;
                }
                
            }
        }
        else if (firstEmpty != -1){
            destiny = firstEmpty;
        }
        else{
            destiny = smallestBig;

            if (yard.hasTrack(TRACK_L) && track_Of_Next != TRACK_L &&
                yard.getLoop().size() < yard.getLoopCapacity())
            {
                int loop_Blocker = 0;
                for (int m = 0; m < yard.getLoop().size(); ++m)
                {
                    if (yard.getLoop().get(m) > before_Next)
                    {
                        loop_Blocker++;
                    }
                }

                if (loop_Blocker <= 1)
                {
                    destiny = TRACK_L;
                }
            }
        }
        go(yard, plan, track_Of_Next, destiny);
    }
}

static void longHaul(const Yard &start, MoveList &plan)
{
    Yard yard = start;
    int numSidings = yard.getNumSidings();
    int trainSize = yard.getTrainSize();

    while (!yard.getArrival().isEmpty())
    {

        int next = yard.nextWagon();
        int top = 0;
        yard.getArrival().peek(top);
        if (top == next)
        {
            go(yard, plan, TRACK_A, TRACK_D);
        }
        else
        {
            int destiny = 1 + ((top - 1) * numSidings) / trainSize;
            go(yard, plan, TRACK_A, destiny);
        }
    }

    planGreedy(yard, plan);
}
void planTrain(const Yard &start, MoveList &plan)
{
    if (!start.hasTrack(TRACK_L) && start.getSidingCapacity() >= start.getTrainSize() && start.getTrainSize() >= 200)
    {
        longHaul(start, plan);
    }
    else
    {
        mainLine(start, plan);
    }
}
