#pragma once

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllexport) const char* Left(const char* str, int n);
__declspec(dllexport) const char* Right(const char* str, int n);
__declspec(dllexport) int Len(const char* str);

#ifdef __cplusplus
}
#endif
