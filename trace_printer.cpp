#include <iostream>
#include <string>
#include <vector>
#include "common.h"
using namespace std;
//const and & = use the original not copy
//print trace diagram: * =running, . =ready, space=not arrived or finished
void printDashes(int lastInstant){
    for (int d = 0; d<2* lastInstant+ 8; d++){//width of header
        cout << "-";
    }
    cout <<endl;
}
void printTrace(const string& policyName, const vector<Process>& procs,const Timeline& tl, int lastInstant, bool isAging){

    cout << policyName;
    for (int s = policyName.size();s<6;s++){
        cout << " ";//print name then spaces till 6 chars
    }
    for (int t =0;t<= lastInstant;t++){
        cout << t%10<< " ";//keep the last digit
    }
    cout << endl;

    printDashes(lastInstant);
    for (int p =0;p<(int)procs.size();p++){
        cout << procs[p].name<<"     ";
        int finish = finishTime(procs[p],tl);// the time the process finished
         for (int t =0;t< lastInstant;t++){
            cout << "|";

            char c = ' ';
            if(tl[t]==procs[p].name){
                c='*';// running
            }
            else if (procs[p].arrival <= t){
                if(isAging || finish == -1 || t<finish){
                    c='.';//ready
                }
            }
            cout << c;
    }
    cout << "| " << endl;//after last cell 
}
    printDashes(lastInstant);//print last dashes
    cout << endl;
}