#include "common.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> splitline(string line, char separator){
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
string removeReturn(string line){
    if (line.size() >0 && line[line.size()-1]== '\r'){
        line.erase(line.size()-1);
    }
    return line;
}

Input parseInput(istream& inp){
    Input i;
    string line;

    getline(inp,line);
    line = removeReturn(line);
    if(line == "trace"){
        i.traceMode = true;
    }
    else{
        i.traceMode = false;
    }

     getline(inp,line);
    line = removeReturn(line);
    vector <string> parts = splitline(line,',');
    for(int k = 0; k< (int)parts.size();k++){
        Policy p;
        vector<string> pieces= splitline(parts[k],'-');
        p.id=stoi(pieces[0]);
        if(pieces.size() == 2){
            p.q=stoi(pieces[1]);
        }
        else{
            p.q=0;
        }
        i.policies.push_back(p);
    }

    getline(inp,line);
    line = removeReturn(line);
    i.lastInstant=stoi(line);

    getline(inp,line);
    line = removeReturn(line);
    int n = stoi(line);

    for(int k =0; k<n;k++){
        getline(inp,line);
        line = removeReturn(line);

        vector<string> fields = splitline(line,',');

        Process p;
        p.name= fields[0][0];
        p.arrival = stoi(fields[1]);
        p.service = stoi(fields[2]);
        p.priority=stoi(fields[2]);

        i.procs.push_back(p);
    }
    

    return i;
}