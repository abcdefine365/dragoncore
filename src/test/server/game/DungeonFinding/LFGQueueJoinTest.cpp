/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Group.h"
#include "LFGMgr.h"
#include "ObjectAccessor.h"
#include "RBAC.h"
#include "SpellAuras.h"
#include "SpellInfoTestHelper.h"
#include "SpellMgr.h"
// Import the fixture last to keep testing::Field out of game headers.
#include "IntegrationTestFixture.h"

#ifndef TEST_F
#define TEST_F(fixture, name) void fixture##_##name()
#endif

namespace lfg
{
namespace
{
constexpr uint32 SPECIFIC_DUNGEON = 900001;
constexpr uint32 RANDOM_DUNGEON = 900002;

class QueueTestGroup : public Group
{
public:
    QueueTestGroup(Player* leader, Player* member, bool continuing)
    {
        m_guid = ObjectGuid::Create<HighGuid::Group>(900001);
        m_leaderGuid = leader->GetGUID();
        m_groupType = continuing ? GROUPTYPE_LFG : GROUPTYPE_NORMAL;
        for (Player* player : { leader, member })
        {
            m_memberSlots.push_back({ player->GetGUID(), player->GetName(), 0, 0, 0 });
            player->SetGroup(this, 0);
        }
    }
};
}

// Exercise JoinLfg itself with private dungeon fixtures, without loading a world database.
class LFGQueueJoinTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();
        _manager = new LFGMgr();
        LFGDungeonData dungeon;
        dungeon.id = SPECIFIC_DUNGEON;
        dungeon.type = LFG_TYPE_DUNGEON;
        _manager->LfgDungeonStore.emplace(dungeon.id, dungeon);
        dungeon.id = RANDOM_DUNGEON;
        dungeon.type = LFG_TYPE_RANDOM;
        _manager->LfgDungeonStore.emplace(dungeon.id, dungeon);
        _manager->CachedDungeonMapStore[0].insert(SPECIFIC_DUNGEON);
        // Unit::AddAura looks up the spell by ID for connected players.
        if (!sSpellMgr->GetSpellInfo(LFG_SPELL_DUNGEON_COOLDOWN))
        {
            sSpellMgr->SetSpellInfoForTest(LFG_SPELL_DUNGEON_COOLDOWN,
                SpellInfoBuilder().WithId(LFG_SPELL_DUNGEON_COOLDOWN)
                    .WithEffect(0, SPELL_EFFECT_APPLY_AURA, SPELL_AURA_DUMMY).Build());
            _registeredCooldown = true;
        }
    }

    void TearDown() override
    {
        for (Player* player : _players)
        {
            player->SetGroup(nullptr);
            player->RemoveAllAuras();
        }
        _group.reset();
        delete _manager;
        IntegrationTestFixture::TearDown();
        if (_registeredCooldown)
            sSpellMgr->SetSpellInfoForTest(LFG_SPELL_DUNGEON_COOLDOWN, nullptr);
    }

    TestPlayer* NewPlayer()
    {
        TestPlayer* player = CreateTestPlayer(900001 + _players.size());
        player->SetMaxHealth(100);
        player->SetHealth(100);
        // Seed this session only, without changing the global permission store or accessing the DB.
        auto& permissions = const_cast<rbac::RBACPermissionContainer&>(
            player->GetSession()->GetRBACData()->GetPermissions());
        permissions.insert(rbac::RBAC_PERM_JOIN_DUNGEON_FINDER);
        _players.push_back(player);
        return player;
    }

    void AddRunCooldown(Player* player)
    {
        Aura* aura = player->AddAura(LFG_SPELL_DUNGEON_COOLDOWN, player);
        ASSERT_NE(aura, nullptr);
        aura->SetMaxDuration(15 * MINUTE * IN_MILLISECONDS);
        aura->SetDuration(aura->GetMaxDuration());
        ASSERT_TRUE(player->HasAura(LFG_SPELL_DUNGEON_COOLDOWN));
    }

    void FailProposal(Player* player, LfgAnswer answer, LfgUpdateType reason = LFG_UPDATETYPE_PROPOSAL_DECLINED)
    {
        ObjectGuid const guid = player->GetGUID();
        _manager->SetState(guid, LFG_STATE_PROPOSAL);
        LfgProposal proposal(SPECIFIC_DUNGEON);
        proposal.players[guid].accept = answer == LFG_ANSWER_DENY ? LFG_ANSWER_PENDING : answer;
        if (Group* group = player->GetGroup())
        {
            ObjectGuid const leader = group->GetLeaderGUID();
            _manager->SetState(group->GetGUID(), LFG_STATE_PROPOSAL);
            _manager->SetState(leader, LFG_STATE_PROPOSAL);
            proposal.players[guid].group = group->GetGUID();
            proposal.players[leader].group = group->GetGUID();
            proposal.players[leader].accept = LFG_ANSWER_AGREE;
        }

        auto [itr, inserted] = _manager->ProposalsStore.emplace(1, proposal);
        ASSERT_TRUE(inserted);
        if (answer == LFG_ANSWER_DENY)
            _manager->UpdateProposal(itr->first, guid, false);
        else
            _manager->RemoveProposal(itr, reason);

        EXPECT_TRUE(_manager->ProposalsStore.empty());
    }

    void ExpectImmediateRequeue(Player* player)
    {
        EXPECT_EQ(State(player), LFG_STATE_NONE);
        EXPECT_FALSE(player->HasAura(LFG_SPELL_DUNGEON_COOLDOWN));
        EXPECT_EQ(Join(player, RANDOM_DUNGEON), LFG_STATE_QUEUED);
        _manager->LeaveLfg(player->GetGUID());
        EXPECT_EQ(Join(player, SPECIFIC_DUNGEON), LFG_STATE_QUEUED);
    }

    void FailConnectedProposal(Player* player, LfgUpdateType reason)
    {
        // Sending the proposal packet reads the selection from the global manager.
        ObjectGuid const guid = player->GetGUID();
        auto previous = sLFGMgr->PlayersStore.extract(guid);
        sLFGMgr->SetSelectedDungeons(guid, { RANDOM_DUNGEON });
        ObjectAccessor::AddObject(player);
        FailProposal(player, reason == LFG_UPDATETYPE_PROPOSAL_FAILED ? LFG_ANSWER_PENDING : LFG_ANSWER_DENY, reason);
        ObjectAccessor::RemoveObject(player);
        sLFGMgr->PlayersStore.erase(guid);
        sLFGMgr->PlayersStore.insert(std::move(previous));
    }

    LfgState Join(Player* player, uint32 dungeon)
    {
        LfgDungeonSet dungeons{ dungeon };
        _manager->JoinLfg(player, PLAYER_ROLE_DAMAGE, dungeons, "");
        return State(player);
    }

    LfgState State(Player* player)
    {
        return _manager->GetState(player->GetGUID());
    }

    void MakeGroup(Player* leader, Player* member, bool continuing = false)
    {
        _group = std::make_unique<QueueTestGroup>(leader, member, continuing);
        if (continuing)
        {
            _manager->SetDungeon(_group->GetGUID(), SPECIFIC_DUNGEON);
            _manager->SetState(_group->GetGUID(), LFG_STATE_DUNGEON);
        }
    }

    LFGMgr* _manager = nullptr;
    std::vector<Player*> _players;
    std::unique_ptr<QueueTestGroup> _group;
    bool _registeredCooldown = false;
};

TEST_F(LFGQueueJoinTest, DeclineAllowsImmediateRandomAndSpecificQueues)
{
    Player* player = NewPlayer();
    FailConnectedProposal(player, LFG_UPDATETYPE_PROPOSAL_DECLINED);
    ExpectImmediateRequeue(player);
}

TEST_F(LFGQueueJoinTest, DeclineWhileDisconnectedDoesNotBlockRequeue)
{
    Player* player = NewPlayer();
    FailProposal(player, LFG_ANSWER_DENY);
    ExpectImmediateRequeue(player);
}

TEST_F(LFGQueueJoinTest, TimeoutAllowsImmediateRandomAndSpecificQueues)
{
    Player* player = NewPlayer();
    FailConnectedProposal(player, LFG_UPDATETYPE_PROPOSAL_FAILED);
    ExpectImmediateRequeue(player);
}

TEST_F(LFGQueueJoinTest, AnotherPlayerDecliningKeepsOtherSoloPlayersQueued)
{
    for (LfgAnswer answer : { LFG_ANSWER_AGREE, LFG_ANSWER_PENDING })
    {
        Player* player = NewPlayer();
        FailProposal(player, answer);
        EXPECT_EQ(State(player), LFG_STATE_QUEUED);
        EXPECT_FALSE(player->HasAura(LFG_SPELL_DUNGEON_COOLDOWN));
    }
}

TEST_F(LFGQueueJoinTest, RandomRunCooldownDoesNotBlockSpecificQueues)
{
    Player* player = NewPlayer();
    AddRunCooldown(player);
    // Same surviving aura after a vote kick, leaving a depleted group, or missing dungeon completion.
    EXPECT_EQ(Join(player, RANDOM_DUNGEON), LFG_STATE_NONE);
    EXPECT_EQ(Join(player, SPECIFIC_DUNGEON), LFG_STATE_QUEUED);
}

TEST_F(LFGQueueJoinTest, DeclinePreservesAnExistingRunCooldown)
{
    Player* player = NewPlayer();
    AddRunCooldown(player);
    FailConnectedProposal(player, LFG_UPDATETYPE_PROPOSAL_DECLINED);
    Aura* cooldown = player->GetAura(LFG_SPELL_DUNGEON_COOLDOWN);
    ASSERT_NE(cooldown, nullptr);
    EXPECT_EQ(cooldown->GetDuration(), 15 * MINUTE * IN_MILLISECONDS);
    EXPECT_EQ(Join(player, RANDOM_DUNGEON), LFG_STATE_NONE);
    EXPECT_EQ(Join(player, SPECIFIC_DUNGEON), LFG_STATE_QUEUED);
}

TEST_F(LFGQueueJoinTest, MemberDeclineAllowsGroupToQueueRandomDungeon)
{
    Player* leader = NewPlayer();
    Player* member = NewPlayer();
    MakeGroup(leader, member);
    FailProposal(member, LFG_ANSWER_DENY);
    EXPECT_EQ(State(leader), LFG_STATE_NONE);
    EXPECT_EQ(State(member), LFG_STATE_NONE);
    EXPECT_EQ(Join(leader, RANDOM_DUNGEON), LFG_STATE_ROLECHECK);
}

TEST_F(LFGQueueJoinTest, MemberTimeoutAllowsGroupToQueueSpecificDungeon)
{
    Player* leader = NewPlayer();
    Player* member = NewPlayer();
    FailProposal(member, LFG_ANSWER_PENDING, LFG_UPDATETYPE_PROPOSAL_FAILED);
    MakeGroup(leader, member);
    EXPECT_EQ(Join(leader, SPECIFIC_DUNGEON), LFG_STATE_ROLECHECK);
}

TEST_F(LFGQueueJoinTest, GroupMemberRunCooldownOnlyBlocksRandomQueues)
{
    Player* leader = NewPlayer();
    Player* member = NewPlayer();
    MakeGroup(leader, member);
    AddRunCooldown(member);
    EXPECT_EQ(Join(leader, RANDOM_DUNGEON), LFG_STATE_NONE);
    EXPECT_EQ(Join(leader, SPECIFIC_DUNGEON), LFG_STATE_ROLECHECK);
}

TEST_F(LFGQueueJoinTest, ContinuingDungeonIgnoresLeaderAndMemberCooldowns)
{
    Player* leader = NewPlayer();
    Player* member = NewPlayer();
    MakeGroup(leader, member, true);
    AddRunCooldown(leader);
    AddRunCooldown(member);
    EXPECT_EQ(Join(leader, SPECIFIC_DUNGEON), LFG_STATE_ROLECHECK);
}
}
