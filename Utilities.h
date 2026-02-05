#ifndef UTILITIES_H
#define UTILITIES_H
#include<iostream>
#include<cmath>
#include<ctime>
using namespace std;
#include"HelperFunctions.h"
string getCurrentTimestamp() {
    time_t now = time(0);
    tm ltm;

#ifdef _WIN32
    localtime_s(&ltm, &now);  
#else
    localtime_r(&now, &ltm);  
#endif

    string timestamp = intToString(1900 + ltm.tm_year) + "-";

    //months 1-12
    if (ltm.tm_mon + 1 < 10) timestamp += "0";
    timestamp += intToString(ltm.tm_mon + 1) + "-";

    
    if (ltm.tm_mday < 10) timestamp += "0";
    timestamp += intToString(ltm.tm_mday) + " ";

    if (ltm.tm_hour < 10) timestamp += "0";
    timestamp += intToString(ltm.tm_hour) + ":";

    if (ltm.tm_min < 10) timestamp += "0";
    timestamp += intToString(ltm.tm_min) + ":";

    if (ltm.tm_sec < 10) timestamp += "0";
    timestamp += intToString(ltm.tm_sec);

    return timestamp;
}


#endif
