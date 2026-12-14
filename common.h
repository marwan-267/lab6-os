#ifndef COMMON_H
#define COMMON_H
#include <istream>
#include <string>
#include <vector>

struct Process{
    char name;// one letter name
    int arrival;//arrival time
    int service;//cpu time it needs(policies 1-7)
    int priority;//same input number used by aging 
};
using Timeline = std::vector<char>;//
enum PolicyId{//policy id
    POLICY_FCFS=1,
    POLICY_RR=2,
    POLICY_SPN=3,
    POLICY_SRT=4,
    POLICY_HRRN=5,
    POLICY_FB1=6,
    POLICY_FB2I=7,
    POLICY_AGING=8
};
struct Policy{
    int id;
    int q;//quantum is 0 if none was given
};
struct Input{
    bool traceMode;//true = trace, false = stats
    std::vector<Policy>policies;//policies to run in order
    int lastInstant;//where timeline end
    std::vector<Process>procs;//processes in input order

};
//scheduling algorithms
Timeline fcfs(const std::vector<Process>&procs, int lastInstant);
Timeline rr(const std::vector<Process>&procs, int lastInstant,int q);
Timeline spn(const std::vector<Process>&procs, int lastInstant);
Timeline srt(const std::vector<Process>&procs, int lastInstant);
Timeline hrrn(const std::vector<Process>&procs, int lastInstant);
Timeline fb1(const std::vector<Process>&procs, int lastInstant);
Timeline fb2i(const std::vector<Process>&procs, int lastInstant);
Timeline aging(const std::vector<Process>&procs, int lastInstant,int q);

//input and output 
Input parseInput(std::istream& in);
void printTrace(const std::string& policyName,const std::vector<Process>&procs, const Timeline& tl, int lastInstant, bool isAging);
void printStats(const std::string& policyName,const std::vector<Process>&procs, const Timeline& tl);

//returns the name of the policy for printing
inline std::string policyName(const Policy& p){
    switch(p.id){
        case POLICY_FCFS: return "FCFS";
        case POLICY_RR: return "RR-" + std::to_string(p.q);
        case POLICY_SPN: return "SPN";
        case POLICY_SRT: return "SRT";
        case POLICY_HRRN: return "HRRN";
        case POLICY_FB1: return "FB-1";
        case POLICY_FB2I: return "FB-2i";
        case POLICY_AGING: return "Aging";
    }
    return "?";
}

//return the time process p finishes or -1 if it never does
inline int finishTime(const Process& p, const Timeline& tl){
    int got = 0;//how many time units p has run so far
    for(int t=0;t<(int)tl.size();++t)
        if(tl[t]==p.name && ++got == p.service) return t+1;
    return -1;
}
#endif