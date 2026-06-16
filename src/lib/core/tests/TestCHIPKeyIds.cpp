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

#include <lib/core/CHIPKeyIds.h>
#include <lib/support/UnitTestRegistration.h>

#include <nlunit-test.h>

using namespace chip;

namespace {

void TestGetType(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetType(ChipKeyId::kNone) == ChipKeyId::kType_None);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetType(ChipKeyId::kFabricSecret) == ChipKeyId::kType_General);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetType(ChipKeyId::kFabricRootKey) == ChipKeyId::kType_AppRootKey);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetType(ChipKeyId::kClientRootKey) == ChipKeyId::kType_AppRootKey);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetType(ChipKeyId::kServiceRootKey) == ChipKeyId::kType_AppRootKey);
}

void TestIsGeneralKey(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsGeneralKey(ChipKeyId::kFabricSecret));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsGeneralKey(ChipKeyId::kNone));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsGeneralKey(ChipKeyId::kFabricRootKey));
}

void TestIsSessionKey(nlTestSuite * inSuite, void * inContext)
{
    uint16_t sessionKeyId = ChipKeyId::MakeSessionKeyId(1);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsSessionKey(sessionKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsSessionKey(ChipKeyId::kFabricSecret));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsSessionKey(ChipKeyId::kNone));
}

void TestIsAppStaticKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppStaticKey(staticKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppStaticKey(ChipKeyId::kFabricSecret));
}

void TestIsAppRotatingKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppRotatingKey(rotatingKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppRotatingKey(ChipKeyId::kFabricSecret));
}

void TestIsAppGroupKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppGroupKey(staticKeyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppGroupKey(rotatingKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppGroupKey(ChipKeyId::kFabricSecret));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppGroupKey(ChipKeyId::kFabricRootKey));
}

void TestIsAppRootKey(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppRootKey(ChipKeyId::kFabricRootKey));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppRootKey(ChipKeyId::kClientRootKey));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppRootKey(ChipKeyId::kServiceRootKey));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppRootKey(ChipKeyId::kFabricSecret));
}

void TestIsAppEpochKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t epochKeyId = ChipKeyId::MakeEpochKeyId(0);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppEpochKey(epochKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppEpochKey(ChipKeyId::kFabricRootKey));
}

void TestIsAppGroupMasterKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t masterKeyId = ChipKeyId::MakeAppGroupMasterKeyId(5);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppGroupMasterKey(masterKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsAppGroupMasterKey(ChipKeyId::kFabricRootKey));
}

void TestMakeSessionKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint16_t keyId = ChipKeyId::MakeSessionKeyId(42);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsSessionKey(keyId));
    NL_TEST_ASSERT(inSuite, (keyId & 0x0FFF) == 42);
}

void TestMakeGeneralKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint16_t keyId = ChipKeyId::MakeGeneralKeyId(7);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsGeneralKey(keyId));
    NL_TEST_ASSERT(inSuite, (keyId & 0x0FFF) == 7);
}

void TestMakeRootKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t keyId = ChipKeyId::MakeRootKeyId(0);
    NL_TEST_ASSERT(inSuite, keyId == ChipKeyId::kFabricRootKey);
    keyId = ChipKeyId::MakeRootKeyId(1);
    NL_TEST_ASSERT(inSuite, keyId == ChipKeyId::kClientRootKey);
    keyId = ChipKeyId::MakeRootKeyId(2);
    NL_TEST_ASSERT(inSuite, keyId == ChipKeyId::kServiceRootKey);
}

void TestMakeEpochKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t keyId = ChipKeyId::MakeEpochKeyId(3);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppEpochKey(keyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetEpochKeyNumber(keyId) == 3);
}

void TestMakeAppGroupMasterKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t keyId = ChipKeyId::MakeAppGroupMasterKeyId(10);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppGroupMasterKey(keyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetAppGroupLocalNumber(keyId) == 10);
}

void TestGetRootKeyNumber(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetRootKeyNumber(ChipKeyId::kFabricRootKey) == 0);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetRootKeyNumber(ChipKeyId::kClientRootKey) == 1);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetRootKeyNumber(ChipKeyId::kServiceRootKey) == 2);
}

void TestIncorporatesEpochKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesEpochKey(rotatingKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IncorporatesEpochKey(ChipKeyId::kFabricRootKey));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IncorporatesEpochKey(ChipKeyId::kFabricSecret));
}

void TestUsesCurrentEpochKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingCurrent = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                               ChipKeyId::MakeAppGroupMasterKeyId(1), true);
    uint32_t rotatingSpecific = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                                ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::UsesCurrentEpochKey(rotatingCurrent));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::UsesCurrentEpochKey(rotatingSpecific));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::UsesCurrentEpochKey(ChipKeyId::kFabricRootKey));
}

void TestIncorporatesRootKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesRootKey(staticKeyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesRootKey(rotatingKeyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesRootKey(ChipKeyId::kFabricRootKey));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IncorporatesRootKey(ChipKeyId::kFabricSecret));
}

void TestIncorporatesAppGroupMasterKey(nlTestSuite * inSuite, void * inContext)
{
    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    uint32_t masterKeyId = ChipKeyId::MakeAppGroupMasterKeyId(5);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesAppGroupMasterKey(staticKeyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IncorporatesAppGroupMasterKey(masterKeyId));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IncorporatesAppGroupMasterKey(ChipKeyId::kFabricRootKey));
}

void TestIsValidKeyId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsValidKeyId(ChipKeyId::kNone));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(ChipKeyId::kFabricSecret));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(ChipKeyId::kFabricRootKey));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(ChipKeyId::kClientRootKey));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(ChipKeyId::kServiceRootKey));

    uint16_t sessionKeyId = ChipKeyId::MakeSessionKeyId(1);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(sessionKeyId));

    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(staticKeyId));

    uint32_t epochKeyId = ChipKeyId::MakeEpochKeyId(2);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(epochKeyId));

    uint32_t masterKeyId = ChipKeyId::MakeAppGroupMasterKeyId(3);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsValidKeyId(masterKeyId));
}

void TestIsMessageSessionId(nlTestSuite * inSuite, void * inContext)
{
    uint16_t sessionKeyId = ChipKeyId::MakeSessionKeyId(1);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsMessageSessionId(sessionKeyId));

    uint32_t staticKeyId = ChipKeyId::MakeAppStaticKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeAppGroupMasterKeyId(1));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsMessageSessionId(staticKeyId));

    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsMessageSessionId(ChipKeyId::kFabricRootKey));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsMessageSessionId(ChipKeyId::kFabricSecret));

    uint32_t rotatingCurrent = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                               ChipKeyId::MakeAppGroupMasterKeyId(1), true);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsMessageSessionId(rotatingCurrent, true));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsMessageSessionId(rotatingCurrent, false));

    uint32_t rotatingSpecific = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                                ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsMessageSessionId(rotatingSpecific, true));
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsMessageSessionId(rotatingSpecific, false));
}

void TestIsSameKeyOrGroup(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsSameKeyOrGroup(ChipKeyId::kFabricSecret, ChipKeyId::kFabricSecret));
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsSameKeyOrGroup(ChipKeyId::kFabricSecret, ChipKeyId::kFabricRootKey));

    uint32_t rotating0 = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                         ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    uint32_t rotating1 = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(1),
                                                         ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsSameKeyOrGroup(rotating0, rotating1));

    uint32_t rotatingDiffMaster = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                                  ChipKeyId::MakeAppGroupMasterKeyId(2), false);
    NL_TEST_ASSERT(inSuite, !ChipKeyId::IsSameKeyOrGroup(rotating0, rotatingDiffMaster));
}

void TestDescribeKey(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(ChipKeyId::kNone), "No Key") == 0);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(ChipKeyId::kFabricSecret), "Fabric Secret") == 0);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(ChipKeyId::kFabricRootKey), "Fabric Root Key") == 0);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(ChipKeyId::kClientRootKey), "Client Root Key") == 0);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(ChipKeyId::kServiceRootKey), "Service Root Key") == 0);

    uint16_t sessionKeyId = ChipKeyId::MakeSessionKeyId(1);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(sessionKeyId), "Session Key") == 0);

    uint32_t epochKeyId = ChipKeyId::MakeEpochKeyId(0);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(epochKeyId), "Application Epoch Key") == 0);

    uint32_t masterKeyId = ChipKeyId::MakeAppGroupMasterKeyId(1);
    NL_TEST_ASSERT(inSuite, strcmp(ChipKeyId::DescribeKey(masterKeyId), "Application Group Master Key") == 0);
}

void TestConvertToStaticAppKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(2),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(5), false);
    uint32_t staticKeyId   = ChipKeyId::ConvertToStaticAppKeyId(rotatingKeyId);
    NL_TEST_ASSERT(inSuite, ChipKeyId::IsAppStaticKey(staticKeyId));
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetRootKeyId(staticKeyId) == ChipKeyId::kFabricRootKey);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetAppGroupLocalNumber(staticKeyId) == 5);
}

void TestUpdateEpochKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(0),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(1), false);
    uint32_t updated       = ChipKeyId::UpdateEpochKeyId(rotatingKeyId, ChipKeyId::MakeEpochKeyId(3));
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetEpochKeyNumber(updated) == 3);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetRootKeyId(updated) == ChipKeyId::kFabricRootKey);
    NL_TEST_ASSERT(inSuite, ChipKeyId::GetAppGroupLocalNumber(updated) == 1);
}

void TestConvertToCurrentAppKeyId(nlTestSuite * inSuite, void * inContext)
{
    uint32_t rotatingKeyId = ChipKeyId::MakeAppRotatingKeyId(ChipKeyId::kFabricRootKey, ChipKeyId::MakeEpochKeyId(2),
                                                             ChipKeyId::MakeAppGroupMasterKeyId(5), false);
    uint32_t currentKeyId  = ChipKeyId::ConvertToCurrentAppKeyId(rotatingKeyId);
    NL_TEST_ASSERT(inSuite, ChipKeyId::UsesCurrentEpochKey(currentKeyId));
}

// clang-format off
const nlTest sTests[] =
{
    NL_TEST_DEF("TestGetType", TestGetType),
    NL_TEST_DEF("TestIsGeneralKey", TestIsGeneralKey),
    NL_TEST_DEF("TestIsSessionKey", TestIsSessionKey),
    NL_TEST_DEF("TestIsAppStaticKey", TestIsAppStaticKey),
    NL_TEST_DEF("TestIsAppRotatingKey", TestIsAppRotatingKey),
    NL_TEST_DEF("TestIsAppGroupKey", TestIsAppGroupKey),
    NL_TEST_DEF("TestIsAppRootKey", TestIsAppRootKey),
    NL_TEST_DEF("TestIsAppEpochKey", TestIsAppEpochKey),
    NL_TEST_DEF("TestIsAppGroupMasterKey", TestIsAppGroupMasterKey),
    NL_TEST_DEF("TestMakeSessionKeyId", TestMakeSessionKeyId),
    NL_TEST_DEF("TestMakeGeneralKeyId", TestMakeGeneralKeyId),
    NL_TEST_DEF("TestMakeRootKeyId", TestMakeRootKeyId),
    NL_TEST_DEF("TestMakeEpochKeyId", TestMakeEpochKeyId),
    NL_TEST_DEF("TestMakeAppGroupMasterKeyId", TestMakeAppGroupMasterKeyId),
    NL_TEST_DEF("TestGetRootKeyNumber", TestGetRootKeyNumber),
    NL_TEST_DEF("TestIncorporatesEpochKey", TestIncorporatesEpochKey),
    NL_TEST_DEF("TestUsesCurrentEpochKey", TestUsesCurrentEpochKey),
    NL_TEST_DEF("TestIncorporatesRootKey", TestIncorporatesRootKey),
    NL_TEST_DEF("TestIncorporatesAppGroupMasterKey", TestIncorporatesAppGroupMasterKey),
    NL_TEST_DEF("TestIsValidKeyId", TestIsValidKeyId),
    NL_TEST_DEF("TestIsMessageSessionId", TestIsMessageSessionId),
    NL_TEST_DEF("TestIsSameKeyOrGroup", TestIsSameKeyOrGroup),
    NL_TEST_DEF("TestDescribeKey", TestDescribeKey),
    NL_TEST_DEF("TestConvertToStaticAppKeyId", TestConvertToStaticAppKeyId),
    NL_TEST_DEF("TestUpdateEpochKeyId", TestUpdateEpochKeyId),
    NL_TEST_DEF("TestConvertToCurrentAppKeyId", TestConvertToCurrentAppKeyId),
    NL_TEST_SENTINEL()
};
// clang-format on

} // namespace

int TestCHIPKeyIds()
{
    nlTestSuite theSuite = { "CHIPKeyIds", &sTests[0], nullptr, nullptr };
    nlTestRunner(&theSuite, nullptr);
    return nlTestRunnerStats(&theSuite);
}

CHIP_REGISTER_TEST_SUITE(TestCHIPKeyIds)
