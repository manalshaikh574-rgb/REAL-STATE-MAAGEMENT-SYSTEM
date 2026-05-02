#pragma once
#include <string>
#include "user.h"
#include <fstream>
#include <iostream>
#include <algorithm>

using namespace std;

// --- conditionLabel ---

inline string conditionLabel(double rating){
    if(rating <= 0.25) return "Bad";
    if(rating <= 0.50) return "Good";
    if(rating <= 0.75) return "Fair";
    return "Excellent";
}

// --- upgradeCondition ---

inline double upgradeCondition(double current){
    if(current <= 0.25) return 0.50;  
    if(current <= 0.50) return 0.75;
    if(current <= 0.75) return 1.00;
    return current;
}

// --- getPrevPropID ---

inline int getPrevPropID(){
    // Updated to .csv
    ifstream file("database/properties.csv");
    if(!file.is_open()) return 100;

    string line, lastId = "";
    while(getline(file, line)){
        line = trim(line);
        if(!line.empty()){
            // Updated to search for comma
            size_t comma = line.find(',');
            if(comma != string::npos)
                lastId = trim(line.substr(0, comma));
        }
    }
    file.close();
    return lastId.empty() ? 100 : stoi(lastId);
}