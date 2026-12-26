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

#include "IsleGunship.h"

namespace
{
    using IsleGunship::Matches;

    // Both cannon ranks and their shared impact must agree with the transport.
    static_assert(Matches(66518, 34929, 195121, 628));
    static_assert(Matches(69495, 34929, 195121, 628));
    static_assert(Matches(66529, 34935, 195276, 628));
    static_assert(Matches(68825, 34935, 195276, 628));
    static_assert(Matches(66655, 34929, 195121, 628));
    static_assert(Matches(66655, 34935, 195276, 628));

    // Level 80 uses the rank resolved at impact, even though the trigger field contains 66655.
    static_assert(Matches(67436, 34929, 195121, 628));
    static_assert(Matches(67436, 34935, 195276, 628));
    static_assert(!Matches(67436, 34944, 195276, 628));
    static_assert(!Matches(67436, 34935, 195276, 571));
    static_assert(!Matches(69495, 34935, 195276, 628));
    static_assert(!Matches(68825, 34929, 195121, 628));
    static_assert(!Matches(67454, 34929, 195121, 628));
    static_assert(!Matches(67456, 34935, 195276, 628));
    static_assert(!Matches(66529, 34929, 195121, 628));
    static_assert(!Matches(66518, 34935, 195276, 628));
    static_assert(!Matches(66655, 34935, 195121, 628));
    static_assert(!Matches(66655, 34929, 195276, 628));
    static_assert(!Matches(66655, 34944, 195276, 628));
    static_assert(!Matches(66655, 34929, 0, 628));
    static_assert(!Matches(67452, 34929, 195121, 628));
    static_assert(!Matches(66541, 34929, 195121, 628));
    static_assert(!Matches(66655, 34929, 195121, 571));
    static_assert(!Matches(66529, 34935, 195276, 603));

    static_assert(IsleGunship::CheckRange(150.0f, 0.0f, 150.0f) == SPELL_CAST_OK);
    static_assert(IsleGunship::CheckRange(150.01f, 0.0f, 150.0f) == SPELL_FAILED_OUT_OF_RANGE);
    static_assert(IsleGunship::CheckRange(10.0f, 10.0f, 150.0f) == SPELL_CAST_OK);
    static_assert(IsleGunship::CheckRange(9.99f, 10.0f, 150.0f) == SPELL_FAILED_TOO_CLOSE);
}
