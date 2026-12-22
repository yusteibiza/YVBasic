#pragma once

#include <string>

namespace YV::Runtime {
    int Len(const char*);
    std::string Left(const char*, int);
    std::string Right(const char*, int);
    double Sin(double);
    double Cos(double);
    double Tan(double);
    double Atan(double);
    double Atan2(double, double);
    double Sqr(double);
    double Exp(double);
    double Log(double);
    int AbsInt(int);
    double AbsDouble(double);
    int IntDouble(double);
    int FixDouble(double);
    int CInt(double);
    long CLng(double);
    double CDbl(int);
    std::string CStr(int);
    std::string CStr(long);
    char Chr(int);
    int Asc(char);
    std::string Hex(unsigned int);
    std::string Oct(unsigned int);
}
