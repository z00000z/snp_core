#pragma once

#include "Export.h"
#include <string>
#include <memory>

namespace snp_core {

class SNP_CORE_API SnpCore {
public:
    SnpCore();
    ~SnpCore();

    SnpCore(const SnpCore&) = delete;
    SnpCore& operator=(const SnpCore&) = delete;

    SnpCore(SnpCore&&) noexcept;
    SnpCore& operator=(SnpCore&&) noexcept;

    bool initialize();
    void shutdown();

    std::string getVersion() const;
    
    int add(int a, int b) const;
    int multiply(int a, int b) const;
    
    std::string processData(const std::string& input) const;

    bool isInitialized() const;

private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
};

extern "C" {
    SNP_CORE_API void* snp_core_create();
    SNP_CORE_API void snp_core_destroy(void* handle);
    SNP_CORE_API int snp_core_add(void* handle, int a, int b);
    SNP_CORE_API int snp_core_multiply(void* handle, int a, int b);
    SNP_CORE_API const char* snp_core_get_version();
}

}
