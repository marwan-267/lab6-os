#include "common.h"
#include <algorithm>
#include <deque>
#include <vector>

static Timeline feedback(const std::vector<Process>& procs, int lastInstant, bool exponentialQuantum) 
{
    Timeline timeline(lastInstant, ' ');
    if (lastInstant <= 0)
        return timeline;

    std::vector<int> remaining;
    remaining.reserve(procs.size());

    for (const Process& p : procs)
        remaining.push_back(std::max(0, p.service));

    std::vector<bool> seen(procs.size(), false);
    std::vector<std::deque<int>> queues(1);
    int now = 0;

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

Timeline hrrn(const std::vector<Process>& procs, int lastInstant) 
{
    Timeline timeline(lastInstant, ' ');
    std::vector<bool> finished(procs.size(), false);
    int now = 0;

    while(now < lastInstant) 
    {
        int selected = -1;
        long long selected_numerator = 0;
        int selected_service = 1;

        for(int i = 0; i < static_cast<int>(procs.size()); ++i) 
        {
            const Process& p = procs[i];
            if(finished[i] || p.arrival > now || p.service <= 0)
                continue;
            const long long numerator = static_cast<long long>(now - p.arrival) + p.service;
            if  (selected == -1 ||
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
