# Windows tests

## Settings test

`tests/config-test.cpp` checks that every setting survives saving and loading. It is built with the plugin and runs in CI. To run it after a build:

```powershell
ctest --test-dir build_x64 -C RelWithDebInfo --output-on-failure
```

## Automated end-to-end test

`Test-Autostarter.ps1` installs the built plugin into OBS Studio, starts OBS with a temporary test loadout, closes OBS, and checks the results. Your own Autostarter settings are backed up first and restored afterwards. The plugin stays installed.

Requirements: Windows 10/11 x64, OBS Studio 33 or later, PowerShell 7, and a completed build (`.github\scripts\Build-Windows.ps1`). The test compiles its helper app with the .NET Framework `csc.exe` that ships with Windows.

Close OBS, open PowerShell 7 **as administrator** in the repository root, and run:

```powershell
pwsh -ExecutionPolicy Bypass -File .\tests\windows\Test-Autostarter.ps1
```

Options:

- `-SkipInstall` uses the plugin that is already installed and does not need administrator rights.
- `-DllPath <path>` tests a specific `autostarter.dll`.
- `-ObsRoot <path>` points to the OBS installation folder if the script can't find it.
- `-KeepArtifacts` keeps the temporary folder with the helper apps and their output.

The script exits with code 0 when every check passes. If you run `Package-Windows.ps1` first, the script also checks both release ZIP layouts.

| Area | What is checked |
| --- | --- |
| Install | DLL lands in `C:\ProgramData\obs-studio\plugins\autostarter`, and any legacy `obs-plugins\64bit` copy is moved aside |
| Command line | `--autostarter <loadout>` launches without the prompt, even with the plugin disabled |
| Launch order and delays | Apps start top to bottom, and a 5 s delay is honoured |
| Arguments | A quoted argument with a space stays one argument, and plain arguments are passed through |
| Paths | An app in a folder whose name has a space and a non-ASCII character starts with the right working directory |
| Shortcuts | A `.lnk` resolves to its target, keeps its working directory, and user arguments follow the shortcut's own |
| Same app twice | One program listed twice with different arguments starts twice |
| Auto-close | Apps, and a child process one of them starts, are closed when OBS exits normally |
| Per-app opt-out | An app with Auto-close unticked keeps running |
| Log | The OBS log shows the module initialized and no launch failures |

## Manual checks

These need the settings window, so they are not automated:

1. **Tools → Autostarter** opens, the window is not clipped (every row control is visible), and the plug-in manager does not mark Autostarter as Legacy.
2. **Add App** lists Start menu shortcuts and Microsoft Store apps, with icons. Search filters the list, and ticking **Also show uninstallers, help files and web links** shows more entries. The first click does not freeze OBS (the list fills in after a few seconds), and opening it again shows the list straight away.
3. Add a Store app (for example Calculator) and a normal `.exe` (**Browse Files**). Reorder them by dragging and with the up and down buttons, and remove one with the X button.
4. The **Delay** box, **Args** button, **Minimized** and **Auto-close** boxes update the row. Args is not available for Store apps. Check that the argument reaches the app.
5. Closing the window with unsaved changes asks **Save**, **Discard** or **Cancel**, and each does the right thing. After Save, restart OBS and check the list is unchanged.
6. **Ask on launch** shows the loadout prompt at startup. Launch starts the apps and Skip doesn't.
7. **Launch Apps** starts the apps in order. An app with **Minimized** ticked ends up minimized, even if it restores its own window after starting.
8. **Quit Apps** during a pending delay cancels the remaining launches.
9. With **Auto-close on OBS exit** ticked, the apps with Auto-close ticked (including a Store app) close when OBS exits. An app with Auto-close unticked stays open, and so does an app that was already running before OBS started.
10. Running the installer a second time keeps your settings and does not duplicate the plugin. Uninstalling removes the plugin folder and leaves other plugins alone.
11. Auto-close asks before it ends an app: type text in Notepad started by Autostarter, close OBS, and check that Notepad gets the chance to save or keep it.
12. An app that needs administrator rights shows the Windows prompt and starts.
13. Closing OBS with unsaved changes in the settings window asks **Save** or **Discard**.
14. With invalid JSON in `config.json`, OBS starts with a Default loadout and `config.json.bad` holds the old content.
15. The installer refuses to run when OBS 32 or older is installed, and leaves the existing plugin in place.
