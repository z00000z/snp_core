#pragma once

#ifdef SNP_CORE_DLL
    #ifdef SNP_CORE_EXPORTS
        #define SNP_CORE_API __declspec(dllexport)
    #else
        #define SNP_CORE_API __declspec(dllimport)
    #endif
#else
    #define SNP_CORE_API
#endif
