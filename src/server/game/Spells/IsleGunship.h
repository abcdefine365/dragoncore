/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef AC_ISLE_GUNSHIP_H
#define AC_ISLE_GUNSHIP_H

#include "AreaDefines.h"
#include "BattlegroundIC.h"
#include "Transport.h"

namespace IsleGunship
{
    // SpellDifficulty rows 501, 1421 and 1221 select the second rank in the level 80 bracket.
    constexpr uint32 Impact = 66655;
    constexpr uint32 Impact80 = 67436;
    constexpr uint32 AllianceShot = 66518;
    constexpr uint32 AllianceShot80 = 69495;
    constexpr uint32 HordeShot = 66529;
    constexpr uint32 HordeShot80 = 68825;

    constexpr bool IsImpactId(uint32 spell)
    {
        return spell == Impact || spell == Impact80;
    }

    constexpr bool Matches(uint32 spell, uint32 cannon, uint32 ship, uint32 map)
    {
        if (map != MAP_ISLE_OF_CONQUEST)
            return false;

        if (cannon == NPC_ALLIANCE_GUNSHIP_CANNON && ship == GO_ALLIANCE_GUNSHIP)
            return spell == AllianceShot || spell == AllianceShot80 || IsImpactId(spell);

        return cannon == NPC_HORDE_GUNSHIP_CANNON && ship == GO_HORDE_GUNSHIP &&
               (spell == HordeShot || spell == HordeShot80 || IsImpactId(spell));
    }

    inline bool IsCannonSpell(uint32 spell, WorldObject const* caster)
    {
        if (!caster->IsCreature())
            return false;

        Transport const* ship = caster->GetTransport();
        return ship && Matches(spell, caster->GetEntry(), ship->GetEntry(), caster->GetMapId());
    }

    inline bool IsLaunch(uint32 spell, WorldObject const* caster)
    {
        return (spell == AllianceShot || spell == AllianceShot80 || spell == HordeShot || spell == HordeShot80) &&
               IsCannonSpell(spell, caster);
    }

    inline bool IsImpact(uint32 spell, WorldObject const* caster, bool triggered, bool hasSource)
    {
        return IsImpactId(spell) && triggered && hasSource && IsCannonSpell(spell, caster);
    }

    constexpr SpellCastResult CheckRange(float horizontal, float minimum, float maximum)
    {
        if (!(horizontal <= maximum))
            return SPELL_FAILED_OUT_OF_RANGE;

        return horizontal < minimum ? SPELL_FAILED_TOO_CLOSE : SPELL_CAST_OK;
    }
}

#endif
