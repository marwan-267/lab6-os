// this file is created by marwan , for implementing the othe 4 scheduling policies (FB1, FB2i, HRRN, Aging) and their respective timeline generation functions.

#include "common.h"
#include <algorithm>
#include <deque>
#include <vector>
/*first i made a generic feedback function that can be used for both FB1 and FB2i policies, then i made the HRRN and Aging functions.
idea : a list of fifo queues, each queue represents a level of priority, 
the first queue is the highest priority and the last queue is the lowest priority. 
when a process arrives, it is added to the first queue. when a process is selected to run, 
it is removed from its current queue and added to the next lower priority queue if it has not finished executing. 
if it has finished executing, it is not added to any queue. if there are no processes in the current queue, 
the scheduler will check the next lower priority queue until it finds a process to run or until all queues are empty. 
if all queues are empty, the scheduler will wait until a process arrives.*/
static Timeline feedback(const std::vector<Process>& procs, int lastInstant, bool exponentialQuantum) 
{
    Timeline timeline(lastInstant, ' '); // starting with ideal cpu
    if (lastInstant <= 0)
        return timeline;

    std::vector<int> remaining;
    remaining.reserve(procs.size());

    for (const Process& p : procs)
        remaining.push_back(std::max(0, p.service));

    std::vector<bool> seen(procs.size(), false);
    std::vector<std::deque<int>> queues(1);
    int now = 0;
/*
    Moves every process that has arrived by `instant` (and was not yet
    queued) to the end of queue 0. Processes arriving at the same instant
    are added in input order, which is our final tie-breaker.*/

    const auto enqueueArrivals = [&](int instant) 
    {
        for (int i = 0; i < static_cast<int>(procs.size()); ++i) 
        {
            if (!seen[i] && procs[i].arrival <= instant) 
            {
                seen[i] = true;
                queues[0].push_back(i);
            }
        }
    };

    while (now < lastInstant) 
    {
        enqueueArrivals(now);
        // find the highest priority queue that has a process to run
        int level = -1;
        for (int i = 0; i < static_cast<int>(queues.size()); ++i) 
        {
            if (!queues[i].empty()) 
            {
                level = i;
                break;
            }
        }
        if (level == -1) 
        {
            ++now;
            continue;
        }

        const int processIndex = queues[level].front();
        queues[level].pop_front();
        const int quantum = exponentialQuantum ? (level >= 30 ? lastInstant : (1 << level)) : 1;
        const int runTime = std::min({quantum, remaining[processIndex], lastInstant - now});

        for (int elapsed = 0; elapsed < runTime; ++elapsed) 
        {
            timeline[now] = procs[processIndex].name;
            --remaining[processIndex];
            ++now;
            if (now < lastInstant)
                enqueueArrivals(now);
        }

        if (remaining[processIndex] > 0 && now < lastInstant) 
        {
            bool someoneWaiting = false;
            for (const std::deque<int>& queue : queues) 
            {
                if (!queue.empty()) 
                {
                    someoneWaiting = true;
                    break;
                }
            }

            const int nextLevel = someoneWaiting ? level + 1 : level;
            if (static_cast<int>(queues.size()) <= nextLevel)
                queues.resize(nextLevel + 1);
            queues[nextLevel].push_back(processIndex);
        }
    }

    return timeline;
}
// hrnn implamantation : the process with the highest response ratio is selected to run next.
// non preemptive
Timeline hrrn(const std::vector<Process>& procs, int lastInstant) 
{
    Timeline timeline(lastInstant, ' ');
    std::vector<bool> finished(procs.size(), false);
    int now = 0;

    while(now < lastInstant) // best candidate selection based on the highest response ratio
    {
        int selected = -1;
        long long selected_numerator = 0;
        int selected_service = 1;

        for(int i = 0; i < static_cast<int>(procs.size()); ++i) 
        {
            const Process& p = procs[i];
            if(finished[i] || p.arrival > now || p.service <= 0) // skip the arrived processes that have finished or have no service time
                continue;
            const long long numerator = static_cast<long long>(now - p.arrival) + p.service;
            if  (selected == -1 || // check that we got the best candidate based on the highest response ratio, if there is a tie, we select the one that arrived first, if there is still a tie, we select the one that appears first in the input order.
                numerator * selected_service > selected_numerator * p.service ||
                (numerator * selected_service == selected_numerator * p.service &&
                (p.arrival < procs[selected].arrival ||
                (p.arrival == procs[selected].arrival && i < selected))))
            {   
                selected_numerator = numerator;
                selected_service = p.service;   
                selected = i;
            }
        }
            if(selected == -1) 
            {
                ++now;
                continue;
            }
            const Process& p = procs[selected];
            const int runTime = std::min(p.service, lastInstant - now);
            for(int elapsed = 0; elapsed < runTime; ++elapsed)
                timeline[now + elapsed] = p.name;
            now += runTime;
            if (runTime == p.service)
                finished[selected] = true;
        
    }
    return timeline;
}

Timeline fb1(const std::vector<Process>& procs, int lastInstant) 
{
    return feedback(procs,lastInstant,false);
}

Timeline fb2i(const std::vector<Process>& procs, int lastInstant) 
{
    return feedback(procs,lastInstant,true);
}
/* next and last policy : the scheduler is called at t=0 and then every q ticks.
   Each call: 
   - newly arrived processes join the end of the ready list,
   - the current process is reset to its initial priority,
   - every ready process gets priority + 1 ,
    - the highest priority wins and runs for q ticks. Ties go to the process that waited longest in the ready list;
   the current process loses ties. Processes never finish. */
Timeline aging(const std::vector<Process>& procs, int lastInstant, int q) 
{
    Timeline timeline(lastInstant, ' ');
    if (lastInstant <= 0)
        return timeline;
    if (q <= 0)
        q = 1;

    std::vector<bool> seen(procs.size(), false);
    std::vector<int> priorities(procs.size());
    std::deque<int> ready;
    int current = -1;

    for (int now = 0; now < lastInstant; now += q) {
        for (int i = 0; i < static_cast<int>(procs.size()); ++i) 
        {
            if (!seen[i] && procs[i].arrival <= now) 
            {
                seen[i] = true;
                priorities[i] = procs[i].priority;
                ready.push_back(i);
            }
        }

        if (current != -1)
            priorities[current] = procs[current].priority;
        for (int i : ready)
            ++priorities[i];

        int bestReady = -1;
        for (int i : ready) {
            if (bestReady == -1 || priorities[i] > priorities[bestReady])
                bestReady = i;
        }

        int selected = current;
        if (bestReady != -1 &&
            (current == -1 || priorities[bestReady] >= priorities[current]))
            selected = bestReady;

        if (selected != current) {
            if (current != -1)
                ready.push_back(current);
            for (auto it = ready.begin(); it != ready.end(); ++it) {
                if (*it == selected) {
                    ready.erase(it);
                    break;
                }
            }
            current = selected;
        }

        if (current != -1) {
            const int end = std::min(lastInstant, now + q);
            for (int t = now; t < end; ++t)
                timeline[t] = procs[current].name;
        }
    }
    return timeline;
}
