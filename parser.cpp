#include "common.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> splitline(string line, char separator){//cut a line into words
    vector<string> words;
    string word = "";

    for (int i =0; i<(int)line.size();i++){
        if(line[i]==separator){
            words.push_back(word);
            word="";
        }
        else{
            word = word +line[i];
        }
    }
    words.push_back(word);
    return words;
}
string removeReturn(string line){//remove \r bec getline removes \n but keeps \r
    if (line.size() >0 && line[line.size()-1]== '\r'){
        line.erase(line.size()-1);
    }
    return line;
}

Input parseInput(istream& inp){
    Input i;//result to be filled
    string line;// current line being read

    getline(inp,line);//line1: read one line
    line = removeReturn(line);//clean it
    if(line == "trace"){
        i.traceMode = true;
    }
    else{
        i.traceMode = false;
    }

    getline(inp,line);//line2: read one line
    line = removeReturn(line);//clean it
    vector <string> parts = splitline(line,',');//cut it at ","
    for(int k = 0; k< (int)parts.size();k++){//for each part make a new policy and cut at "-"
        Policy p;
        vector<string> pieces= splitline(parts[k],'-');
        p.id=stoi(pieces[0]);//stoi turn text into a number,pieces[0] is policy number
        if(pieces.size() == 2){
            p.q=stoi(pieces[1]);//pieces[1] is quantum if size = 2
        }
        else{
            p.q=0;
        }
        i.policies.push_back(p);
    }

    getline(inp,line);//line3: read one line
    line = removeReturn(line);//clean it
    i.lastInstant=stoi(line);//read last instant 

    getline(inp,line);//line4:read one line
    line = removeReturn(line);//clean it
    int n = stoi(line);// read number of processes n

    for(int k =0; k<n;k++){//repeat n times 
        getline(inp,line);
        line = removeReturn(line);

        vector<string> fields = splitline(line,',');//cut at ","

        Process p;//make a new process 
        p.name= fields[0][0];//first letter of first word
        p.arrival = stoi(fields[1]);
        p.service = stoi(fields[2]);//third field goes to both service and priority, policies 1-7 use service
        p.priority=stoi(fields[2]);//aging uses priority

        i.procs.push_back(p);//keep input order
    }
    

    return i;//return back to main
}