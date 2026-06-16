/*
 *
 *    Copyright (c) 2024 Project CHIP Authors
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

#include <protocols/bdx/StatusCode.h>
#include <lib/core/CHIPError.h>
#include <lib/support/UnitTestRegistration.h>

#include <nlunit-test.h>

using namespace chip;
using namespace chip::bdx;

namespace {

void TestIncorrectStateMapping(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_ERROR_INCORRECT_STATE) == StatusCode::kUnexpectedMessage);
}

void TestInvalidArgumentMapping(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_ERROR_INVALID_ARGUMENT) == StatusCode::kBadMessageContents);
}

void TestUnsupportedFeatureMapping(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite,
                   GetBdxStatusCodeFromChipError(CHIP_ERROR_UNSUPPORTED_CHIP_FEATURE) == StatusCode::kTransferMethodNotSupported);
}

void TestUnknownResourceMapping(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite,
                   GetBdxStatusCodeFromChipError(CHIP_ERROR_UNKNOWN_RESOURCE_ID) == StatusCode::kFileDesignatorUnknown);
}

void TestUnmappedErrorReturnsUnknown(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_ERROR_INTERNAL) == StatusCode::kUnknown);
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_ERROR_NO_MEMORY) == StatusCode::kUnknown);
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_ERROR_TIMEOUT) == StatusCode::kUnknown);
    NL_TEST_ASSERT(inSuite, GetBdxStatusCodeFromChipError(CHIP_NO_ERROR) == StatusCode::kUnknown);
}

void TestStatusCodeValues(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kLengthTooLarge) == 0x0012);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kLengthTooShort) == 0x0013);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kLengthMismatch) == 0x0014);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kLengthRequired) == 0x0015);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kBadMessageContents) == 0x0016);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kBadBlockCounter) == 0x0017);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kUnexpectedMessage) == 0x0018);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kResponderBusy) == 0x0019);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kTransferFailedUnknownError) == 0x001F);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kTransferMethodNotSupported) == 0x0050);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kFileDesignatorUnknown) == 0x0051);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kStartOffsetNotSupported) == 0x0052);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kVersionNotSupported) == 0x0053);
    NL_TEST_ASSERT(inSuite, static_cast<uint16_t>(StatusCode::kUnknown) == 0x005F);
}

// clang-format off
const nlTest sTests[] =
{
    NL_TEST_DEF("TestIncorrectStateMapping", TestIncorrectStateMapping),
    NL_TEST_DEF("TestInvalidArgumentMapping", TestInvalidArgumentMapping),
    NL_TEST_DEF("TestUnsupportedFeatureMapping", TestUnsupportedFeatureMapping),
    NL_TEST_DEF("TestUnknownResourceMapping", TestUnknownResourceMapping),
    NL_TEST_DEF("TestUnmappedErrorReturnsUnknown", TestUnmappedErrorReturnsUnknown),
    NL_TEST_DEF("TestStatusCodeValues", TestStatusCodeValues),
    NL_TEST_SENTINEL()
};
// clang-format on

} // namespace

int TestBdxStatusCode()
{
    nlTestSuite theSuite = { "BdxStatusCode", &sTests[0], nullptr, nullptr };
    nlTestRunner(&theSuite, nullptr);
    return nlTestRunnerStats(&theSuite);
}

CHIP_REGISTER_TEST_SUITE(TestBdxStatusCode)
