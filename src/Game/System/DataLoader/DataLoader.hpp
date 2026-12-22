#pragma once


class CDataLoader
{
public:
    static void Initialize(void);
    static void Terminate(void);
    static void Period(void);
    static bool IsLoadEnd(void);
    static void Regist(int32 fid);
    static void RegistEntityOnly(int32 fid, const char* pszEntityName);
    static void RegistEntityOnly(const char* fname, const char* pszEntityName);
    static void Regist(const char* fname, bool bList = false);
};