#include <cstdio>
#include "common.h"

void printStats(const std::string& policyName, const std::vector<Process>& procs,const Timeline& tl) 
{
    std::printf("%s\n", policyName.c_str());

    std::printf("%-11s|", "Process");
    for (const Process& p : procs)
        std::printf("  %c  |", p.name);
    std::printf("\n");

    std::printf("%-11s|", "Arrival");
    for (const Process& p : procs)
        std::printf("%3d  |", p.arrival);
    std::printf("\n");

    std::printf("%-11s|", "Service");
    for (const Process& p : procs)
        std::printf("%3d  |", p.service);
    std::printf(" Mean|\n");

    std::printf("%-11s|", "Finish");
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
        const int turnaround = finishTime(p, tl) - p.arrival;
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
