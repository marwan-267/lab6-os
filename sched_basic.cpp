#include <vector>
#include "common.h"
#include <queue>
using namespace std;


Timeline fcfs(const vector<Process>& procs, int lastInstant){
Timeline tl(lastInstant,' ');
vector<Process>sorted = procs;
for(int i =0;i<(int)sorted.size();i++){
    for(int j = 0; j<(int)sorted.size()-1;j++){
        if (sorted[j].arrival>sorted[j+1].arrival){
            Process temp = sorted[j];
            sorted[j]=sorted[j+1];
            sorted[j+1]=temp;
        }
    }
}
int t = 0;
for(int k =0 ;k<(int)sorted.size();k++){
    if(t<sorted[k].arrival){
        t = sorted[k].arrival;
    }
    for(int s = 0;s< sorted[k].service;s++){
        if(t<lastInstant){
            tl[t]=sorted[k].name;
        }
        t++;
    }
}
return tl;
}




void addArrivals(int t,const vector<Process>& procs, vector<int>& added,queue<int>& ready){
   for(int i = 0;i<(int)procs.size();i++){
    if(added[i]== 0 && procs[i].arrival<= t){
        ready.push(i);
        added[i]=1;
    }
   }

}

Timeline rr(const vector<Process>& procs, int lastInstant,int q){
    Timeline tl(lastInstant,' ');
    int n = procs.size();

    vector<int> remaining(n);
    vector <int> added(n,0);
    for (int i = 0;i<n;i++){
        remaining[i]=procs[i].service;
    }
    queue<int> ready;
    int t = 0;
    while(t< lastInstant){
        addArrivals(t,procs,added,ready);

        if (ready.empty()){
            t++;
            continue;
        }
        int cur = ready.front();
        ready.pop();

        int run = q;
        if(remaining[cur]<run){
            run = remaining[cur];
        }
        for(int s = 0; s< run;s++){
            if(t<lastInstant){
                tl[t]=procs[cur].name;
            }
            t++;
            remaining[cur]--;

            addArrivals(t,procs,added,ready);
        }
        if(remaining[cur]>0){
            ready.push(cur);
        }
    }
    return tl;
}


Timeline spn(const vector<Process>& procs, int lastInstant){
     Timeline tl(lastInstant,' ');
    int n = procs.size();

    vector<int> done(n,0);
    int t = 0;
    int finishedcount=0;

    while(t<lastInstant && finishedcount <n){
        int best = -1;
        for(int i = 0; i<n; i++){
            if(done[i]==0 && procs[i].arrival <=t){
                if(best == -1){
                best = i;
            }
            else if(procs[i].service <procs[best].service){
                best = i;
            }
            else if (procs[i].service == procs[best].service && procs[i].arrival < procs[best].arrival){
                best = i;
            }
            }
            
        }
        if (best == -1){
            t++;
            continue;
         }
        for (int s=0;s<procs[best].service;s++){
            if(t<lastInstant){
                tl[t] = procs[best].name;
            }
            t++;
        }
        done[best]=1;
        finishedcount++;
    }
    return tl;

}

Timeline srt(const vector<Process>& procs, int lastInstant){
     Timeline tl(lastInstant,' ');
    int n = procs.size();

    vector<int> remaining(n,0);
    for(int i = 0;i<n;i++){
        remaining[i] = procs[i].service;
    }
    for (int t = 0; t<lastInstant; t++){
        int best = -1;
        for(int i = 0;i <n; i++){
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
        if(best!= -1){
            tl[t] = procs[best].name;
            remaining[best]--;
        }
    }
    return tl;
}
