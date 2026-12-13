#include <iostream>
#include <string>
#include <vector>
#include "common.h"
using namespace std;

void printDashes(int lastInstant){
    for (int d = 0; d<2* lastInstant+ 8; d++){
        cout << "-";
    }
    cout <<endl;
}
void printTrace(const string& policyName, const vector<Process>& procs,const Timeline& tl, int lastInstant, bool isAging){

    cout << policyName;
    for (int s = policyName.size();s<6;s++){
        cout << " ";
    }
    for (int t =0;t<= lastInstant;t++){
        cout << t%10<< " ";
    }
    cout << endl;

    printDashes(lastInstant);
    for (int p =0;p<(int)procs.size();p++){
        cout << procs[p].name<<"     ";
        int finish = finishTime(procs[p],tl);
         for (int t =0;t< lastInstant;t++){
            cout << "|";

            char c = ' ';
            if(tl[t]==procs[p].name){
                c='*';
            }
            else if (procs[p].arrival <= t){
                if(isAging || finish == -1 || t<finish){
                    c='.';
                }
            }
            cout << c;
    }
    cout << "| " << endl;
}
    printDashes(lastInstant);
    cout << endl;
}