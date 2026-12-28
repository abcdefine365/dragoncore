-- Allow a ghost returning to its own Violet Hold corpse to operate the exterior gate.
UPDATE `gameobject_template` SET `ScriptName` = 'go_frozen_halls_portcullis' WHERE `entry` = 193019 AND `ScriptName` = '' AND `AIName` = '';
