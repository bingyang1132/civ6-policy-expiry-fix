-- Civ6DllLoader: load the Gathering Storm GameCore through the loader shell.
-- The game looks for GameCore DLLs in the Binaries/Win64 folder of the package named by
-- GameCores.PackageId (base row in DLC/Expansion2/Config/Expansion2_Config.xml:
-- PackageId = the expansion's id, DllPrefix = GameCore_XP2). Pointing PackageId at this
-- mod's id makes the game load GameCore_XP2_Shell_FinalRelease.dll from this mod's
-- Binaries/Win64 (loader integration rule). If several loader mods are enabled the last
-- one wins, which is fine: the shell file is the same in all of them.
UPDATE GameCores SET PackageId = 'b735fa70-3e0f-4b2a-b572-1229f3c01837', DllPrefix = 'GameCore_XP2_Shell' WHERE GameCore = 'Expansion2';
