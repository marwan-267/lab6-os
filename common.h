#ifndef COMMON_H
#define COMMON_H

#include <istream>
#include <string>
#include <vector>

struct Process {
    char name;     
    int  arrival;
    int  service;  
    int  priority; 
};

using Timeline = std::vector<char>;

enum PolicyId {
    POLICY_FCFS  = 1,
    POLICY_RR    = 2,
    POLICY_SPN   = 3,
    POLICY_SRT   = 4,
    POLICY_HRRN  = 5,
    POLICY_FB1   = 6,
    POLICY_FB2I  = 7,
    POLICY_AGING = 8 
};

struct Policy {
    int id;
    int q; 
};

struct Input {
    bool                 traceMode; 
    std::vector<Policy>  policies;  
    int                  lastInstant;  
    std::vector<Process> procs;     
};

Timeline fcfs(const std::vector<Process>& procs, int lastInstant);
Timeline rr  (const std::vector<Process>& procs, int lastInstant, int q);
Timeline spn (const std::vector<Process>& procs, int lastInstant);
Timeline srt (const std::vector<Process>& procs, int lastInstant);

Timeline hrrn (const std::vector<Process>& procs, int lastInstant);
Timeline fb1  (const std::vector<Process>& procs, int lastInstant);
Timeline fb2i (const std::vector<Process>& procs, int lastInstant);
Timeline aging(const std::vector<Process>& procs, int lastInstant, int q);

Input parseInput(std::istream& in);
void  printTrace(const std::string& policyName, const std::vector<Process>& procs, const Timeline& tl, int lastInstant, bool isAging);

void  printStats(const std::string& policyName, const std::vector<Process>& procs, const Timeline& tl);

inline std::string policyName(const Policy& p) {
    switch (p.id) {
        case POLICY_FCFS:  return "FCFS";
        case POLICY_RR:    return "RR-" + std::to_string(p.q);
        case POLICY_SPN:   return "SPN";
        case POLICY_SRT:   return "SRT";
        case POLICY_HRRN:  return "HRRN";
        case POLICY_FB1:   return "FB-1";
        case POLICY_FB2I:  return "FB-2i";
        case POLICY_AGING: return "Aging";
    }
    return "?";
}

inline int finishTime(const Process& p, const Timeline& tl) {
    int got = 0;
    for (int t = 0; t < (int)tl.size(); ++t)
        if (tl[t] == p.name && ++got == p.service) return t + 1;
    return -1;
}

#endif 
