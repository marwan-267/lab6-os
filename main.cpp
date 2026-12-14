#include <iostream>
#include "common.h"

int main() {
    //read the whole input into one struct
    Input in = parseInput(std::cin);
// run the policies one by one in the order they were given
    for (const Policy& pol : in.policies)
    {
        Timeline tl;
        switch(pol.id)//call the algorithm that matches the policy id 
        {
            case POLICY_FCFS:  tl = fcfs(in.procs, in.lastInstant); break;
            case POLICY_RR:    tl = rr(in.procs, in.lastInstant, pol.q); break;
            case POLICY_SPN:   tl = spn(in.procs, in.lastInstant); break;
            case POLICY_SRT:   tl = srt(in.procs, in.lastInstant); break;
            case POLICY_HRRN:  tl = hrrn(in.procs, in.lastInstant); break;
            case POLICY_FB1:   tl = fb1(in.procs, in.lastInstant); break;
            case POLICY_FB2I:  tl = fb2i(in.procs, in.lastInstant); break;
            case POLICY_AGING: tl = aging(in.procs, in.lastInstant, pol.q); break;
        }
        
        //print the diagram or stats
        if(in.traceMode)
            printTrace(policyName(pol), in.procs, tl, in.lastInstant, pol.id == POLICY_AGING);
        else
            printStats(policyName(pol), in.procs, tl);
    }
    return 0;
}
