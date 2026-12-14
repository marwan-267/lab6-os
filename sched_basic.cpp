#include <vector>
#include "common.h"
#include <queue>
using namespace std;
//all functions return a timeline of size lastInstant

//first come first serve,no preemption

Timeline fcfs(const vector<Process>& procs, int lastInstant){
Timeline tl(lastInstant,' ');// cpu is idle initially so fill timeline with spaces
vector<Process>sorted = procs;
for(int i =0;i<(int)sorted.size();i++){
    for(int j = 0; j<(int)sorted.size()-1;j++){
        if (sorted[j].arrival>sorted[j+1].arrival){//sort by arrival time
            Process temp = sorted[j];//swap two processes
            sorted[j]=sorted[j+1];
            sorted[j+1]=temp;
        }
    }
}
int t = 0;//current time 
for(int k =0 ;k<(int)sorted.size();k++){//take each process in arrival order and run it to completion
    if(t<sorted[k].arrival){//if cpu idle, move time forward to when the next process arrives
        t = sorted[k].arrival;
    }
    for(int s = 0;s< sorted[k].service;s++){//run the process to completion
        if(t<lastInstant){
            tl[t]=sorted[k].name;
        }
        t++;
    }
}
return tl;
}



//helper func
void addArrivals(int t,const vector<Process>& procs, vector<int>& added,queue<int>& ready){ //put every process that arrived by time t in ready queue
   //& (change real not copy)
    for(int i = 0;i<(int)procs.size();i++){
    if(added[i]== 0 && procs[i].arrival<= t){
        ready.push(i);
        added[i]=1;
    }
   }

}

Timeline rr(const vector<Process>& procs, int lastInstant,int q){
    Timeline tl(lastInstant,' ');
    int n = procs.size();// number of processes

    vector<int> remaining(n);//how much process i  still needs
    vector <int> added(n,0);//1 if process i was already put in the queue
    for (int i = 0;i<n;i++){
        remaining[i]=procs[i].service;
    }
    queue<int> ready;
    int t = 0;
    while(t< lastInstant){
        addArrivals(t,procs,added,ready);// put every process that has arrived by now

        if (ready.empty()){
            t++;
            continue;//cpu is idle if none is ready
        }
        int cur = ready.front();//get the  process in ready queue front
        ready.pop();//pop from ready queue

        int run = q;// run for q units or less if it finishes first
        if(remaining[cur]<run){
            run = remaining[cur];
        }
        for(int s = 0; s< run;s++){//run one unit at a time
            if(t<lastInstant){
                tl[t]=procs[cur].name;
            }
            t++;//move time forward
            remaining[cur]--;//reduce remaining time by 1

            addArrivals(t,procs,added,ready);//add any neww arrivals right away
        }
        if(remaining[cur]>0){//if process not finished, put it at back of ready queue
            ready.push(cur);
        }
    }
    return tl;
}


Timeline spn(const vector<Process>& procs, int lastInstant){
    //when cpu is free,pick the shortest process,not preemptive
    Timeline tl(lastInstant,' ');
    int n = procs.size();

    vector<int> done(n,0);//1 if process i is done
    int t = 0;
    int finishedcount=0;// how many are done

    while(t<lastInstant && finishedcount <n){//while there is still time and processes to finish
        int best = -1;//number of best process so far,-1 if none found
        for(int i = 0; i<n; i++){
            if(done[i]==0 && procs[i].arrival <=t){
                if(best == -1){
                best = i;
            }
            else if(procs[i].service <procs[best].service){//process with a shorter service time replaces the current best
                best = i;
            }
            else if (procs[i].service == procs[best].service && procs[i].arrival < procs[best].arrival){
                best = i;
            }//if service time is the same,the one that arrived earlier wins.
            }
            
        }
        if (best == -1){
            t++;
            continue;
         }// move forward and look again if no process is ready
        for (int s=0;s<procs[best].service;s++){//run the best process to the end,mark it done, count it and repeat
            if(t<lastInstant){
                tl[t] = procs[best].name;
            }
            t++;
        }
        done[best]=1;//mark it done
        finishedcount++;
    }
    return tl;

}

Timeline srt(const vector<Process>& procs, int lastInstant){
    //the preemptive version of spn 
    Timeline tl(lastInstant,' ');
    int n = procs.size();

    vector<int> remaining(n,0);
    for(int i = 0;i<n;i++){
        remaining[i] = procs[i].service;
    }
    for (int t = 0; t<lastInstant; t++){// decide which process to run at each time unit
        int best = -1;
        for(int i = 0;i <n; i++){//same as spn but check remaining time instead of service time
            if(remaining[i]>0 && procs[i].arrival<= t){
                if(best == -1){
                    best = i;
                }
                else if(remaining[i]< remaining[best]){
                    best = i;
                }
                else if(remaining[i]==remaining[best] && procs[i].arrival<procs[best].arrival){
                    best = i;
                }
            }
        }
        if(best!= -1){//if we found one,run for one unit and reduce remaining time
            tl[t] = procs[best].name;
            remaining[best]--;
        }
    }
    return tl;
}
