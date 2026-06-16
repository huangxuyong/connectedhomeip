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

#include <app/util/ember-strings.h>
#include <lib/support/UnitTestRegistration.h>

#include <nlunit-test.h>

#include <cstring>

namespace {

void TestStringLength_Normal(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 5, 'H', 'e', 'l', 'l', 'o' };
    NL_TEST_ASSERT(inSuite, emberAfStringLength(buf) == 5);
}

void TestStringLength_Empty(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0 };
    NL_TEST_ASSERT(inSuite, emberAfStringLength(buf) == 0);
}

void TestStringLength_Invalid(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0xFF };
    NL_TEST_ASSERT(inSuite, emberAfStringLength(buf) == 0);
}

void TestLongStringLength_Normal(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0x05, 0x00, 'H', 'e', 'l', 'l', 'o' };
    NL_TEST_ASSERT(inSuite, emberAfLongStringLength(buf) == 5);
}

void TestLongStringLength_LargerValue(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0x00, 0x01 }; // 256 in little-endian
    NL_TEST_ASSERT(inSuite, emberAfLongStringLength(buf) == 256);
}

void TestLongStringLength_Empty(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0x00, 0x00 };
    NL_TEST_ASSERT(inSuite, emberAfLongStringLength(buf) == 0);
}

void TestLongStringLength_Invalid(nlTestSuite * inSuite, void * inContext)
{
    uint8_t buf[] = { 0xFF, 0xFF };
    NL_TEST_ASSERT(inSuite, emberAfLongStringLength(buf) == 0);
}

void TestCopyString_Normal(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 3, 'a', 'b', 'c' };
    uint8_t dest[5] = { 0 };
    emberAfCopyString(dest, src, 4);
    NL_TEST_ASSERT(inSuite, dest[0] == 3);
    NL_TEST_ASSERT(inSuite, memcmp(dest + 1, "abc", 3) == 0);
}

void TestCopyString_Truncated(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 5, 'H', 'e', 'l', 'l', 'o' };
    uint8_t dest[4] = { 0 };
    emberAfCopyString(dest, src, 2);
    NL_TEST_ASSERT(inSuite, dest[0] == 2);
    NL_TEST_ASSERT(inSuite, memcmp(dest + 1, "He", 2) == 0);
}

void TestCopyString_NullSrc(nlTestSuite * inSuite, void * inContext)
{
    uint8_t dest[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    emberAfCopyString(dest, nullptr, 3);
    NL_TEST_ASSERT(inSuite, dest[0] == 0);
}

void TestCopyString_InvalidSrc(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 0xFF };
    uint8_t dest[4] = { 0 };
    emberAfCopyString(dest, src, 3);
    NL_TEST_ASSERT(inSuite, dest[0] == 0xFF);
}

void TestCopyLongString_Normal(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 0x03, 0x00, 'x', 'y', 'z' };
    uint8_t dest[6] = { 0 };
    emberAfCopyLongString(dest, src, 4);
    NL_TEST_ASSERT(inSuite, dest[0] == 0x03);
    NL_TEST_ASSERT(inSuite, dest[1] == 0x00);
    NL_TEST_ASSERT(inSuite, memcmp(dest + 2, "xyz", 3) == 0);
}

void TestCopyLongString_Truncated(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 0x05, 0x00, 'H', 'e', 'l', 'l', 'o' };
    uint8_t dest[5] = { 0 };
    emberAfCopyLongString(dest, src, 2);
    NL_TEST_ASSERT(inSuite, dest[0] == 0x02);
    NL_TEST_ASSERT(inSuite, dest[1] == 0x00);
    NL_TEST_ASSERT(inSuite, memcmp(dest + 2, "He", 2) == 0);
}

void TestCopyLongString_NullSrc(nlTestSuite * inSuite, void * inContext)
{
    uint8_t dest[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    emberAfCopyLongString(dest, nullptr, 10);
    NL_TEST_ASSERT(inSuite, dest[0] == 0);
    NL_TEST_ASSERT(inSuite, dest[1] == 0);
}

void TestCopyLongString_InvalidSrc(nlTestSuite * inSuite, void * inContext)
{
    uint8_t src[]  = { 0xFF, 0xFF };
    uint8_t dest[4] = { 0 };
    emberAfCopyLongString(dest, src, 10);
    NL_TEST_ASSERT(inSuite, dest[0] == 0xFF);
    NL_TEST_ASSERT(inSuite, dest[1] == 0xFF);
}

// clang-format off
const nlTest sTests[] =
{
    NL_TEST_DEF("TestStringLength_Normal", TestStringLength_Normal),
    NL_TEST_DEF("TestStringLength_Empty", TestStringLength_Empty),
    NL_TEST_DEF("TestStringLength_Invalid", TestStringLength_Invalid),
    NL_TEST_DEF("TestLongStringLength_Normal", TestLongStringLength_Normal),
    NL_TEST_DEF("TestLongStringLength_LargerValue", TestLongStringLength_LargerValue),
    NL_TEST_DEF("TestLongStringLength_Empty", TestLongStringLength_Empty),
    NL_TEST_DEF("TestLongStringLength_Invalid", TestLongStringLength_Invalid),
    NL_TEST_DEF("TestCopyString_Normal", TestCopyString_Normal),
    NL_TEST_DEF("TestCopyString_Truncated", TestCopyString_Truncated),
    NL_TEST_DEF("TestCopyString_NullSrc", TestCopyString_NullSrc),
    NL_TEST_DEF("TestCopyString_InvalidSrc", TestCopyString_InvalidSrc),
    NL_TEST_DEF("TestCopyLongString_Normal", TestCopyLongString_Normal),
    NL_TEST_DEF("TestCopyLongString_Truncated", TestCopyLongString_Truncated),
    NL_TEST_DEF("TestCopyLongString_NullSrc", TestCopyLongString_NullSrc),
    NL_TEST_DEF("TestCopyLongString_InvalidSrc", TestCopyLongString_InvalidSrc),
    NL_TEST_SENTINEL()
};
// clang-format on

} // namespace

int TestEmberStrings()
{
    nlTestSuite theSuite = { "EmberStrings", &sTests[0], nullptr, nullptr };
    nlTestRunner(&theSuite, nullptr);
    return nlTestRunnerStats(&theSuite);
}

CHIP_REGISTER_TEST_SUITE(TestEmberStrings)
