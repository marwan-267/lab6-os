//this file is created by marwan , it helps in printing one schadualing policy statistics in a tabular format

#include <cstdio>
#include "common.h"

void printStats(const std::string& policyName, const std::vector<Process>& procs,const Timeline& tl) 
{
    std::printf("%s\n", policyName.c_str()); // policy name

    std::printf("%-11s|", "Process"); // process name
    for (const Process& p : procs)
        std::printf("  %c  |", p.name);
    std::printf("\n");

    std::printf("%-11s|", "Arrival"); // arrival time
    for (const Process& p : procs)
        std::printf("%3d  |", p.arrival);
    std::printf("\n");

    std::printf("%-11s|", "Service"); // servide time
    for (const Process& p : procs)
        std::printf("%3d  |", p.service);
    std::printf(" Mean|\n");

    std::printf("%-11s|", "Finish"); // finish time
    for (const Process& p : procs)
        std::printf("%3d  |", finishTime(p, tl));
    std::printf("-----|\n");

    double turnaroundTotal = 0.0;
    double normTurnTotal = 0.0;
    std::vector<int> turnarounds;
    std::vector<double> normTurns;
    turnarounds.reserve(procs.size());
    normTurns.reserve(procs.size());

    for (const Process& p : procs) 
    {
        const int turnaround = finishTime(p, tl) - p.arrival; // gaurd against division by zero for normTurn calculation
        const double normTurn = p.service != 0 ? static_cast<double>(turnaround) / p.service : 0.0;
        turnarounds.push_back(turnaround);
        normTurns.push_back(normTurn);
        turnaroundTotal += turnaround;
        normTurnTotal += normTurn;
    }

    std::printf("%-11s|", "Turnaround");
    for (int turnaround : turnarounds)
        std::printf("%3d  |", turnaround);
    std::printf("%5.2f|\n", procs.empty() ? 0.0 : turnaroundTotal / procs.size());

    std::printf("%-11s|", "NormTurn");
    for (double normTurn : normTurns)
        std::printf("%5.2f|", normTurn);
    std::printf("%5.2f|\n\n", procs.empty() ? 0.0 : normTurnTotal / procs.size());
}
