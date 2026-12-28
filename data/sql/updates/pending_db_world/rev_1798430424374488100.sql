-- Operate only the three Frozen Halls exterior doors for returning ghosts.
UPDATE `gameobject_template` SET `ScriptName` = 'go_frozen_halls_portcullis' WHERE `entry` IN (201759, 201760, 201761) AND `ScriptName` = '' AND `AIName` = '';
