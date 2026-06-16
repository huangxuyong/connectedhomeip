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

#include <lib/core/NodeId.h>
#include <lib/core/PeerId.h>
#include <lib/core/ScopedNodeId.h>
#include <lib/support/UnitTestRegistration.h>

#include <nlunit-test.h>

using namespace chip;

namespace {

void TestIsOperationalNodeId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, !IsOperationalNodeId(kUndefinedNodeId));
    NL_TEST_ASSERT(inSuite, IsOperationalNodeId(1));
    NL_TEST_ASSERT(inSuite, IsOperationalNodeId(0x0123456789ABCDEFULL));
    NL_TEST_ASSERT(inSuite, IsOperationalNodeId(kMaxOperationalNodeId));
    NL_TEST_ASSERT(inSuite, !IsOperationalNodeId(kMaxOperationalNodeId + 1));
    NL_TEST_ASSERT(inSuite, !IsOperationalNodeId(kMinGroupNodeId));
    NL_TEST_ASSERT(inSuite, !IsOperationalNodeId(kMinCASEAuthTag));
    NL_TEST_ASSERT(inSuite, !IsOperationalNodeId(kMinPAKEKeyId));
}

void TestIsGroupId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, IsGroupId(kMinGroupNodeId));
    NL_TEST_ASSERT(inSuite, IsGroupId(kMinGroupNodeId + 1));
    NL_TEST_ASSERT(inSuite, IsGroupId(0xFFFF'FFFF'FFFF'FFFFULL));
    NL_TEST_ASSERT(inSuite, !IsGroupId(kMaxOperationalNodeId));
    NL_TEST_ASSERT(inSuite, !IsGroupId(kUndefinedNodeId));
    NL_TEST_ASSERT(inSuite, !IsGroupId(1));
}

void TestIsCASEAuthTag(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, IsCASEAuthTag(kMinCASEAuthTag));
    NL_TEST_ASSERT(inSuite, IsCASEAuthTag(kMaxCASEAuthTag));
    NL_TEST_ASSERT(inSuite, IsCASEAuthTag(kMinCASEAuthTag + 100));
    NL_TEST_ASSERT(inSuite, !IsCASEAuthTag(kUndefinedNodeId));
    NL_TEST_ASSERT(inSuite, !IsCASEAuthTag(1));
    NL_TEST_ASSERT(inSuite, !IsCASEAuthTag(kMinGroupNodeId));
}

void TestIsPAKEKeyId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, IsPAKEKeyId(kMinPAKEKeyId));
    NL_TEST_ASSERT(inSuite, IsPAKEKeyId(kMaxPAKEKeyId));
    NL_TEST_ASSERT(inSuite, !IsPAKEKeyId(kUndefinedNodeId));
    NL_TEST_ASSERT(inSuite, !IsPAKEKeyId(1));
    NL_TEST_ASSERT(inSuite, !IsPAKEKeyId(kMinGroupNodeId));
}

void TestNodeIdFromGroupId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, NodeIdFromGroupId(0) == kMinGroupNodeId);
    NL_TEST_ASSERT(inSuite, NodeIdFromGroupId(1) == kMinGroupNodeId + 1);
    NL_TEST_ASSERT(inSuite, IsGroupId(NodeIdFromGroupId(0x1234)));
}

void TestGroupIdFromNodeId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, GroupIdFromNodeId(kMinGroupNodeId) == 0);
    NL_TEST_ASSERT(inSuite, GroupIdFromNodeId(kMinGroupNodeId + 0x1234) == 0x1234);
    NL_TEST_ASSERT(inSuite, GroupIdFromNodeId(NodeIdFromGroupId(42)) == 42);
}

void TestNodeIdFromPAKEKeyId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, NodeIdFromPAKEKeyId(0) == kMinPAKEKeyId);
    NL_TEST_ASSERT(inSuite, NodeIdFromPAKEKeyId(1) == kMinPAKEKeyId + 1);
    NL_TEST_ASSERT(inSuite, IsPAKEKeyId(NodeIdFromPAKEKeyId(0)));
}

void TestPAKEKeyIdFromNodeId(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, PAKEKeyIdFromNodeId(kMinPAKEKeyId) == 0);
    NL_TEST_ASSERT(inSuite, PAKEKeyIdFromNodeId(NodeIdFromPAKEKeyId(100)) == 100);
}

void TestPeerIdConstruction(nlTestSuite * inSuite, void * inContext)
{
    PeerId peer1;
    NL_TEST_ASSERT(inSuite, peer1.GetNodeId() == kUndefinedNodeId);
    NL_TEST_ASSERT(inSuite, peer1.GetCompressedFabricId() == kUndefinedCompressedFabricId);

    PeerId peer2(0xABCD, 0x1234);
    NL_TEST_ASSERT(inSuite, peer2.GetCompressedFabricId() == 0xABCD);
    NL_TEST_ASSERT(inSuite, peer2.GetNodeId() == 0x1234);
}

void TestPeerIdSetters(nlTestSuite * inSuite, void * inContext)
{
    PeerId peer;
    peer.SetNodeId(42).SetCompressedFabricId(99);
    NL_TEST_ASSERT(inSuite, peer.GetNodeId() == 42);
    NL_TEST_ASSERT(inSuite, peer.GetCompressedFabricId() == 99);
}

void TestPeerIdEquality(nlTestSuite * inSuite, void * inContext)
{
    PeerId a(100, 200);
    PeerId b(100, 200);
    PeerId c(100, 201);
    PeerId d(101, 200);

    NL_TEST_ASSERT(inSuite, a == b);
    NL_TEST_ASSERT(inSuite, !(a != b));
    NL_TEST_ASSERT(inSuite, a != c);
    NL_TEST_ASSERT(inSuite, a != d);
}

void TestScopedNodeIdConstruction(nlTestSuite * inSuite, void * inContext)
{
    ScopedNodeId defaultId;
    NL_TEST_ASSERT(inSuite, defaultId.GetNodeId() == kUndefinedNodeId);
    NL_TEST_ASSERT(inSuite, defaultId.GetFabricIndex() == kUndefinedFabricIndex);
    NL_TEST_ASSERT(inSuite, !defaultId.IsOperational());

    ScopedNodeId operational(0x1234, 1);
    NL_TEST_ASSERT(inSuite, operational.GetNodeId() == 0x1234);
    NL_TEST_ASSERT(inSuite, operational.GetFabricIndex() == 1);
    NL_TEST_ASSERT(inSuite, operational.IsOperational());
}

void TestScopedNodeIdIsOperational(nlTestSuite * inSuite, void * inContext)
{
    NL_TEST_ASSERT(inSuite, ScopedNodeId(1, 1).IsOperational());
    NL_TEST_ASSERT(inSuite, !ScopedNodeId(kUndefinedNodeId, 1).IsOperational());
    NL_TEST_ASSERT(inSuite, !ScopedNodeId(1, kUndefinedFabricIndex).IsOperational());
    NL_TEST_ASSERT(inSuite, !ScopedNodeId(kMinGroupNodeId, 1).IsOperational());
}

void TestScopedNodeIdEquality(nlTestSuite * inSuite, void * inContext)
{
    ScopedNodeId a(100, 1);
    ScopedNodeId b(100, 1);
    ScopedNodeId c(100, 2);
    ScopedNodeId d(200, 1);

    NL_TEST_ASSERT(inSuite, a == b);
    NL_TEST_ASSERT(inSuite, !(a != b));
    NL_TEST_ASSERT(inSuite, a != c);
    NL_TEST_ASSERT(inSuite, a != d);
}

// clang-format off
const nlTest sTests[] =
{
    NL_TEST_DEF("TestIsOperationalNodeId", TestIsOperationalNodeId),
    NL_TEST_DEF("TestIsGroupId", TestIsGroupId),
    NL_TEST_DEF("TestIsCASEAuthTag", TestIsCASEAuthTag),
    NL_TEST_DEF("TestIsPAKEKeyId", TestIsPAKEKeyId),
    NL_TEST_DEF("TestNodeIdFromGroupId", TestNodeIdFromGroupId),
    NL_TEST_DEF("TestGroupIdFromNodeId", TestGroupIdFromNodeId),
    NL_TEST_DEF("TestNodeIdFromPAKEKeyId", TestNodeIdFromPAKEKeyId),
    NL_TEST_DEF("TestPAKEKeyIdFromNodeId", TestPAKEKeyIdFromNodeId),
    NL_TEST_DEF("TestPeerIdConstruction", TestPeerIdConstruction),
    NL_TEST_DEF("TestPeerIdSetters", TestPeerIdSetters),
    NL_TEST_DEF("TestPeerIdEquality", TestPeerIdEquality),
    NL_TEST_DEF("TestScopedNodeIdConstruction", TestScopedNodeIdConstruction),
    NL_TEST_DEF("TestScopedNodeIdIsOperational", TestScopedNodeIdIsOperational),
    NL_TEST_DEF("TestScopedNodeIdEquality", TestScopedNodeIdEquality),
    NL_TEST_SENTINEL()
};
// clang-format on

} // namespace

int TestNodeId()
{
    nlTestSuite theSuite = { "NodeId", &sTests[0], nullptr, nullptr };
    nlTestRunner(&theSuite, nullptr);
    return nlTestRunnerStats(&theSuite);
}

CHIP_REGISTER_TEST_SUITE(TestNodeId)
