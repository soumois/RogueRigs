---
id: build-toolchain
description: "Build requirements and commands: UE 5.8, MSVC 14.50, command-line build for agents, editor launch, plugins, regenerating project files."
parent: pipelines-index
kind: doc
---
# Build and toolchain

- Project file: `C:\Workspace\RogueRigs\RogueRigs.uproject` (the old `Documents\Unreal Projects\RogueRigs` path no longer exists; corrected in task-528, where the build ran from here).
- Engine: Unreal Engine 5.8. Project from the Top Down template (C++); Twin Stick variant as the base. The Strategy variant and the root top-down classes (`RogueRigsCharacter`, `RogueRigsGameMode`, `RogueRigsPlayerController`) are deleted ([[task-002-04-delete-template-cpp]]); `Source/RogueRigs` holds the module files and one folder per system: `AimIndicator/`, `Camera/`, `Damage/`, `Debug/`, `Drone/`, `Enemies/`, `Explosions/`, `FlowField/`, `GAS/`, `Grid/`, `Pickups/`, `Player/`, `Pool/`, `Progression/`, `Projectiles/`, `Save/` (task-593), `Settings/`, `Tests/`, `Text/`, `UI/`, `Upgrades/`, `Weapons/`, `World/` (the `Variant_TwinStick/` template code and its content were deleted in task-560, with their include paths and the StateTree modules of `RogueRigs.Build.cs`). `Niagara` is a private module dependency again since task-025-01 (damage numbers, [[sys-damage-numbers]]).
- Compiler: MSVC 14.50 (Visual Studio 2026, workload "Game development with C++"). MSVC 14.40–14.43 are rejected by UE 5.8.
- After a toolchain change: right-click `RogueRigs.uproject` → Generate Visual Studio project files.
- Agents run build, tests, headless Python and the editor through `node Tools/unreal/ue.js` (owner 2026-11-15; same call from Bash and PowerShell, short answer, full output in `Saved/Logs/ue-last.log`): `build` (refuses while the editor runs), `test <prefix> [--render]` (passed and failed counts, each failed test with its error lines), `py <script.py>` (LogPython lines), `editor status | open | close` (`open` returns once the MCP server answers: no sleep loop). The raw commands below are what it runs; type them only if the script fails, with a comment holding `rr-raw` and the reason (the `tool-guard` hook of `.claude/settings.json` refuses them otherwise).
- Icons, material instances, simple Blueprints and weapon catalogue entries: `node Tools/unreal/ue.js assets <sheet.json>`, a JSON sheet instead of a script per asset (format: head of `Tools/unreal/assets.py`; owner 2026-12-23).
- Command-line build, editor closed (exit code 0 = success, compiler errors on stdout):
  `"C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" RogueRigsEditor Win64 Development -Project="C:\Workspace\RogueRigs\RogueRigs.uproject" -WaitMutex`
  From Git Bash, run it through PowerShell (verified in task-001-03 and task-002-04):
  `powershell.exe -NoProfile -Command "& 'C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat' RogueRigsEditor Win64 Development '-Project=C:\Workspace\RogueRigs\RogueRigs.uproject' -WaitMutex"`
  UBT currently picks MSVC 14.51 and warns it is not a preferred version; the build still succeeds. Expected engine-header warnings: C4996 from `Character.h` (`GetMovementBase`) and `HierarchicalInstancedStaticMeshComponent.h` (`BuildComponentInstanceData`).
- Headless automation tests, editor closed, after a successful build (verified in task-006-05; exit code 0 = all passed; results in `Saved/Logs/RogueRigs.log`, lines `Test Completed. Result={Success|Fail}` and `TEST COMPLETE. EXIT CODE`):
  `"C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "C:\Workspace\RogueRigs\RogueRigs.uproject" -ExecCmds="Automation RunTests RogueRigs.Dig;Quit" -unattended -nullrhi -nosplash -nop4 -log`
  From Git Bash, through PowerShell with a timeout:
  `timeout 900 powershell.exe -NoProfile -Command "& 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\Workspace\RogueRigs\RogueRigs.uproject' '-ExecCmds=Automation RunTests RogueRigs.Dig;Quit' -unattended -nullrhi -nosplash -nop4 -log; exit \$LASTEXITCODE"`
  Replace `RogueRigs.Dig` by `RogueRigs.Weapons` for the weapon tests, or by `RogueRigs` to run every project test. Tests: [[sys-automation-tests]].
- Test scope (owner 2026-11-03, task-423: 276 tests ran for a console command): no gameplay change (debug console command, Node tool, doc, config line) = build only, no test run. Gameplay change = only the family `RogueRigs.<Family>` of the system touched (family names under Relations of [[sys-automation-tests]]), or a narrower prefix when a test targets the change (`RogueRigs.Weapons.Pierce`). The full `RogueRigs` suite only on owner request, or when the shared harness (`RRTestHarness`) or a data loader changed.
- Staged Development game (perf checks outside the editor, [[sys-stress]] `-Exe`; output `Saved/StagedBuilds/Windows/`, not committed; single command, exits 0 since [[task-019-01-asset-manager]], ≈ 6 min cold, a few minutes warm):
  `RunUAT.bat BuildCookRun -project=<uproject> -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -map=/Game/RogueRigs/Maps/L_MainMenu+/Game/RogueRigs/Maps/L_ArenaM1 -unattended -utf8output` (verified in [[task-365-01-cook-arena-map]]: ≈ 6m45s, cook 149 s, exit 0; the manifest lists both maps).
  `Config/DefaultGame.ini` `[/Script/UnrealEd.ProjectPackagingSettings]` carries `+MapsToCook=(FilePath="/Game/RogueRigs/Maps/L_MainMenu")` and `+MapsToCook=(FilePath="/Game/RogueRigs/Maps/L_ArenaM1")`. A map reached only by a string path (`OpenLevel(NewRunMapName)`) is not cooked on its own: the earlier package held only L_MainMenu. A new map opened by name must be added to this list and to `-map=`.
  `Config/DefaultGame.ini` declares a `GameFeatureData` entry in `[/Script/Engine.AssetManagerSettings]` `PrimaryAssetTypesToScan` (scans the empty `/Game/Unused`): the GameFeatures plugin, pulled in by an enabled plugin, logs an error without it and the cook fails with exit 25. Staged run, no map argument (starts on L_MainMenu): `Saved/StagedBuilds/Windows/RogueRigs.exe -windowed -log` (add `-ExecCmds=rr.Menu.NewRun` to test New Run, [[sys-main-menu]]); log in `Saved/StagedBuilds/Windows/RogueRigs/Saved/Logs/`.
- Launch the editor on the project:
  `"C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "C:\Workspace\RogueRigs\RogueRigs.uproject"`
- Plugins: GameplayAbilities is enabled in `RogueRigs.uproject`; `GameplayAbilities`, `GameplayTags`, `GameplayTasks` are public module dependencies of `RogueRigs.Build.cs` ([[task-004-01-enable-gas]]). StateTree is already enabled by the template.
- `Source/RogueRigsEditor` does not exist (only `RogueRigsEditor.Target.cs`); create it only if the Slate debug tool returns ([[wishlist]]).
- Rendering settings: see [[perf-risks]].

- Niagara never runs under `-nullrhi` (`FApp::CanEverRender()` is false): tests guard their Niagara checks; to check Niagara for real, run the same command with `-RenderOffScreen` instead of `-nullrhi`.

## Relations
- [[pipelines-index]] — parent index.
- [[editor-workflow]] — when to compile with the editor closed.
- [[sys-automation-tests]] — the tests the headless command runs.
- [[sys-main-menu]] — the packaged New Run check that needs both maps cooked.
- [[task-365-01-cook-arena-map]] — the task that added MapsToCook.
