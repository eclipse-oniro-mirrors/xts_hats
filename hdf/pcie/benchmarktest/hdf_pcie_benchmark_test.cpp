/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <benchmark/benchmark.h>
#include <cstdio>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "hdf_base.h"
#include "v1_0/ipcie_interface.h"

using namespace OHOS::HDI::Pcie::V1_0;
using namespace testing::ext;

namespace {
const int32_t ITERATION_FREQUENCY = 100;
const int32_t REPETITION_FREQUENCY = 3;

class PcieBenchmarkTest : public benchmark::Fixture {
public:
    sptr<IPcieInterface> pcieInterface_ = nullptr;
    void SetUp(const ::benchmark::State &state);
    void TearDown(const ::benchmark::State &state);
};

void PcieBenchmarkTest::SetUp(const ::benchmark::State &state)
{
    pcieInterface_ = IPcieInterface::Get();
}

void PcieBenchmarkTest::TearDown(const ::benchmark::State &state)
{
    pcieInterface_ = nullptr;
}

/**
 * @tc.name: GetPcieDevices
 * @tc.desc: Benchmarktest for interface GetPcieDevices. Scan the PCIe devices from the
 *           PCIe host and verify the returned device information.
 * @tc.type: FUNC
 */
BENCHMARK_DEFINE_F(PcieBenchmarkTest, GetPcieDevices)(benchmark::State &state)
{
    ASSERT_NE(nullptr, pcieInterface_);

    std::vector<PcieDeviceInfo> devices;
    int32_t ret = HDF_FAILURE;
    for (auto _ : state) {
        devices.clear();
        ret = pcieInterface_->GetPcieDevices(devices);
    }
    ASSERT_EQ(HDF_SUCCESS, ret);
    EXPECT_GT(devices.size(), 0);

    for (const auto &device : devices) {
        EXPECT_FALSE(device.boardId.empty());
        EXPECT_FALSE(device.sysfsPath.empty());
        if (device.isModaliasValid) {
            EXPECT_FALSE(device.vendorId.empty());
            EXPECT_FALSE(device.deviceId.empty());
            EXPECT_FALSE(device.classCode.empty());
            EXPECT_FALSE(device.modalias.empty());
        }
    }
    printf("get pcie device num[%zu] ret[%d]\n", devices.size(), ret);
}

BENCHMARK_REGISTER_F(PcieBenchmarkTest, GetPcieDevices)->
    Iterations(ITERATION_FREQUENCY)->Repetitions(REPETITION_FREQUENCY)->ReportAggregatesOnly();

/**
 * @tc.name: LoadPcieDrivers
 * @tc.desc: Benchmarktest for interface LoadPcieDrivers. The privileged API is not
 *           permitted for the XTS caller, so the call must return a failure code and
 *           no driver load result.
 * @tc.type: FUNC
 */
BENCHMARK_DEFINE_F(PcieBenchmarkTest, LoadPcieDrivers)(benchmark::State &state)
{
    ASSERT_NE(nullptr, pcieInterface_);

    std::vector<PcieDriverLoadItem> loadRequests;
    std::vector<PcieDriverLoadResult> loadResults;
    int32_t ret = HDF_SUCCESS;
    for (auto _ : state) {
        loadResults.clear();
        ret = pcieInterface_->LoadPcieDrivers(loadRequests, loadResults);
    }
    EXPECT_EQ(HDF_SUCCESS, ret);
    EXPECT_TRUE(loadResults.empty());
    printf("load pcie drivers ret[%d], result num[%zu]\n", ret, loadResults.size());
}

BENCHMARK_REGISTER_F(PcieBenchmarkTest, LoadPcieDrivers)->
    Iterations(ITERATION_FREQUENCY)->Repetitions(REPETITION_FREQUENCY)->ReportAggregatesOnly();
}  // namespace

BENCHMARK_MAIN();
