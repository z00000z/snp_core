#include "snp_core/SnpCore.h"

#include <cblas.h>    // BLAS C 接口
// #include <lapacke.h>  // LAPACK C 接口（OpenBLAS 自带）

#include <sstream>

#include "logger.h"
#ifdef MODULE
#undef MODULE
#define MODULE "snpcore.__main"
#endif

namespace snp_core {

class SnpCore::Impl {
   public:
    bool initialized = false;
    int operationCount = 0;
};

SnpCore::SnpCore() : pImpl(std::make_unique<Impl>()) {
    // 初始化日志记录器
    const auto logLevel = LogLevel::Debug;
    const auto moduleList = std::vector<std::string>{"snpcore.__main"};

    Logger::getInstance().setLogLevel(moduleList, logLevel, logLevel);
    Logger::getInstance().setDefaultLogFile("snp_core.log");

    LOG_INFO("SnpCore created");
}

SnpCore::~SnpCore() {
    if (pImpl && pImpl->initialized) {
        shutdown();
    }
    LOG_DEBUG("SnpCore destroyed");
}

SnpCore::SnpCore(SnpCore&&) noexcept = default;
SnpCore& SnpCore::operator=(SnpCore&&) noexcept = default;

bool SnpCore::initialize() {
    if (!pImpl) {
        LOG_ERROR("SnpCore::initialize failed - pImpl is null");
        return false;
    }

    if (pImpl->initialized) {
        LOG_WARN("SnpCore::initialize - already initialized");
        return true;
    }

    pImpl->initialized = true;
    pImpl->operationCount = 0;

    LOG_INFO("SnpCore initialized successfully");
    LOG_DEBUG("Operation count reset to 0");

    return true;
}

void SnpCore::shutdown() {
    if (!pImpl) {
        LOG_ERROR("SnpCore::shutdown failed - pImpl is null");
        return;
    }

    if (!pImpl->initialized) {
        LOG_WARN("SnpCore::shutdown - not initialized");
        return;
    }

    LOG_INFO("SnpCore shutting down. Total operations: %d", pImpl->operationCount);
    pImpl->initialized = false;
}

std::string SnpCore::getVersion() const {
    LOG_INFO("SnpCore::getVersion called");
    return "1.0.0";
}

int SnpCore::add(int a, int b) const {
    if (!pImpl) {
        LOG_ERROR("SnpCore::add failed - pImpl is null");
        return 0;
    }

    pImpl->operationCount++;
    int result = a + b;

    LOG_INFO("add(%d, %d) = %d [operation # %d]", a, b, result, pImpl->operationCount);

    return result;
}

int SnpCore::multiply(int a, int b) const {
    if (!pImpl) {
        LOG_ERROR("SnpCore::multiply failed - pImpl is null");
        return 0;
    }

    pImpl->operationCount++;
    int result = a * b;

    LOG_INFO("multiply(%d, %d) = %d [operation # %d]", a, b, result, pImpl->operationCount);

    return result;
}

std::string SnpCore::processData(const std::string& input) const {
    if (!pImpl) {
        LOG_ERROR("SnpCore::processData failed - pImpl is null");
        return "";
    }

    pImpl->operationCount++;

    std::ostringstream oss;
    oss << "Processed: " << input << " [Operations: " << pImpl->operationCount << "]";
    std::string result = oss.str();

    LOG_INFO("processData(\"%s\") = \"%s\"", input.c_str(), result.c_str());

    return result;
}

bool SnpCore::isInitialized() const {
    bool result = pImpl && pImpl->initialized;
    LOG_INFO("SnpCore::isInitialized = %d", result);
    return result;
}

extern "C" {

void* snp_core_create() {
    LOG_INFO("snp_core_create - creating new instance");
    return new SnpCore();
}

void snp_core_destroy(void* handle) {
    if (!handle) {
        LOG_ERROR("snp_core_destroy failed - handle is null");
        return;
    }
    LOG_INFO("snp_core_destroy - destroying instance");
    delete static_cast<SnpCore*>(handle);
}

int snp_core_add(void* handle, int a, int b) {
    if (!handle) {
        LOG_ERROR("snp_core_add failed - handle is null");
        return 0;
    }
    return static_cast<SnpCore*>(handle)->add(a, b);
}

int snp_core_multiply(void* handle, int a, int b) {
    if (!handle) {
        LOG_ERROR("snp_core_multiply failed - handle is null");
        return 0;
    }
    return static_cast<SnpCore*>(handle)->multiply(a, b);
}

const char* snp_core_get_version() {
    static const char* version = "1.0.0";
    return version;
}
}

}  // namespace snp_core
