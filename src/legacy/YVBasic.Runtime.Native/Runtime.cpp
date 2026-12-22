#include "Runtime.h"
#include <cstring>
#include <string>

const char* Left(const char* str, int n)
{
    if (!str) return "";
    int len = static_cast<int>(strlen(str));
    if (n < 0) n = 0;
    if (n > len) n = len;
    std::string s(str, n);
    char* res = new char[n + 1];
    memcpy(res, s.c_str(), n + 1);
    return res;
}

const char* Right(const char* str, int n)
{
    if (!str) return "";
    int len = static_cast<int>(strlen(str));
    if (n < 0) n = 0;
    if (n > len) n = len;
    std::string s(str + len - n, n);
    char* res = new char[n + 1];
    memcpy(res, s.c_str(), n + 1);
    return res;
}

int Len(const char* str)
{
    return str ? static_cast<int>(strlen(str)) : 0;
}
