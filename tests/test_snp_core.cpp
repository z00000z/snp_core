#include <gtest/gtest.h>
#include "snp_core/SnpCore.h"

using namespace snp_core;

class SnpCoreTest : public ::testing::Test {
protected:
    void SetUp() override {
        core = std::make_unique<SnpCore>();
    }

    void TearDown() override {
        if (core && core->isInitialized()) {
            core->shutdown();
        }
        core.reset();
    }

    std::unique_ptr<SnpCore> core;
};

TEST_F(SnpCoreTest, GetVersion) {
    EXPECT_EQ(core->getVersion(), "1.0.0");
}

TEST_F(SnpCoreTest, InitializeAndShutdown) {
    EXPECT_FALSE(core->isInitialized());
    
    EXPECT_TRUE(core->initialize());
    EXPECT_TRUE(core->isInitialized());
    
    core->shutdown();
    EXPECT_FALSE(core->isInitialized());
}

TEST_F(SnpCoreTest, AddOperation) {
    core->initialize();
    
    EXPECT_EQ(core->add(2, 3), 5);
    EXPECT_EQ(core->add(-5, 5), 0);
    EXPECT_EQ(core->add(100, 200), 300);
    EXPECT_EQ(core->add(0, 0), 0);
}

TEST_F(SnpCoreTest, MultiplyOperation) {
    core->initialize();
    
    EXPECT_EQ(core->multiply(2, 3), 6);
    EXPECT_EQ(core->multiply(-5, 5), -25);
    EXPECT_EQ(core->multiply(10, 10), 100);
    EXPECT_EQ(core->multiply(0, 100), 0);
}

TEST_F(SnpCoreTest, ProcessData) {
    core->initialize();
    
    std::string result = core->processData("test");
    EXPECT_NE(result.find("Processed:"), std::string::npos);
    EXPECT_NE(result.find("test"), std::string::npos);
}

TEST_F(SnpCoreTest, MultipleOperations) {
    core->initialize();
    
    core->add(1, 1);
    core->multiply(2, 2);
    std::string result = core->processData("multi");
    
    EXPECT_NE(result.find("Operations: 3"), std::string::npos);
}

TEST_F(SnpCoreTest, MoveConstructor) {
    core->initialize();
    EXPECT_TRUE(core->isInitialized());
    
    SnpCore movedCore = std::move(*core);
    EXPECT_TRUE(movedCore.isInitialized());
}

TEST_F(SnpCoreTest, MoveAssignment) {
    core->initialize();
    
    SnpCore otherCore;
    otherCore = std::move(*core);
    
    EXPECT_TRUE(otherCore.isInitialized());
}

class SnpCoreCApiTest : public ::testing::Test {
protected:
    void SetUp() override {
        handle = snp_core_create();
        ASSERT_NE(handle, nullptr);
    }

    void TearDown() override {
        if (handle) {
            snp_core_destroy(handle);
            handle = nullptr;
        }
    }

    void* handle = nullptr;
};

TEST_F(SnpCoreCApiTest, GetVersion) {
    const char* version = snp_core_get_version();
    EXPECT_STREQ(version, "1.0.0");
}

TEST_F(SnpCoreCApiTest, CreateAndDestroy) {
    EXPECT_NE(handle, nullptr);
}

TEST_F(SnpCoreCApiTest, AddOperation) {
    EXPECT_EQ(snp_core_add(handle, 2, 3), 5);
    EXPECT_EQ(snp_core_add(handle, -5, 5), 0);
    EXPECT_EQ(snp_core_add(handle, 100, 200), 300);
}

TEST_F(SnpCoreCApiTest, MultiplyOperation) {
    EXPECT_EQ(snp_core_multiply(handle, 2, 3), 6);
    EXPECT_EQ(snp_core_multiply(handle, -5, 5), -25);
    EXPECT_EQ(snp_core_multiply(handle, 10, 10), 100);
}

TEST_F(SnpCoreCApiTest, NullHandleOperations) {
    EXPECT_EQ(snp_core_add(nullptr, 1, 2), 0);
    EXPECT_EQ(snp_core_multiply(nullptr, 1, 2), 0);
}

TEST_F(SnpCoreCApiTest, MultipleHandles) {
    void* handle2 = snp_core_create();
    ASSERT_NE(handle2, nullptr);
    
    EXPECT_EQ(snp_core_add(handle, 1, 2), 3);
    EXPECT_EQ(snp_core_add(handle2, 3, 4), 7);
    
    snp_core_destroy(handle2);
}
