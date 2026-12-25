; -----------------------------------------------------------------------------------------
;   author          : Kutay Coskuner
;   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
;   last update     : 2026-12-25
;   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
;                     Check outputs before relying on them.
; -----------------------------------------------------------------------------------------
; posture-reminder.iss -- Inno Setup script for the Windows installer
; (posture-reminder-<version>-win-x64-setup.exe).
;
; Packs the folder that `tasks.py --deploy` makes and, on the user's PC:
;   - installs it per user (%LOCALAPPDATA%\Programs\Posture Reminder, no admin) or, if
;     chosen in the setup, for all users (Program Files, asks for admin)
;   - adds a Start menu shortcut
;   - adds an uninstaller, which also removes the start at login; settings.ini stays
;
; Requires: Inno Setup 6.3+ (ISCC.exe). Run it through scripts/tasks.py --installer, which
; passes the values below with /D; the version and URL come from CMakeLists.txt that way.
;   AppVersion  e.g. 0.1.0
;   AppUrl      project homepage
;   DeployDir   dist\posture-reminder-<version>-win-x64-portable (the --deploy folder)
;   OutputDir   where the setup exe goes (dist\)
;   OutputName  the setup's file name without .exe; tasks.py names every package
;
; Gotchas: AppId must never change -- Windows uses it to find the installed version for
; updates and uninstall. Paths below are relative to this file ({#SourcePath}).

#define AppName "Posture Reminder"
#define AppExe "posture-reminder.exe"

#ifndef AppVersion
  #error AppVersion is missing; build the installer with: python scripts/tasks.py --installer
#endif
#ifndef DeployDir
  #error DeployDir is missing; build the installer with: python scripts/tasks.py --installer
#endif
#ifndef AppUrl
  #define AppUrl ""
#endif
#ifndef OutputDir
  #define OutputDir SourcePath + "..\..\dist"
#endif
#ifndef OutputName
  #define OutputName "posture-reminder-" + AppVersion + "-win-x64-setup"
#endif

[Setup]
AppId={{9268418C-447D-42B5-9377-1BF638D50CFC}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher=Kutay Coskuner
AppPublisherURL={#AppUrl}
AppSupportURL={#AppUrl}/issues
AppUpdatesURL={#AppUrl}/releases
VersionInfoVersion={#AppVersion}
DefaultDirName={autopf}\{#AppName}
DisableProgramGroupPage=yes
; per user by default, no admin; the setup offers "all users" as well
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
; the start-at-login value below belongs to the user even in an "all users" install
UsedUserAreasWarning=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
; force: a tray app has no window that could be asked to close before an update
CloseApplications=force
LicenseFile={#SourcePath}..\..\LICENSE
SetupIconFile={#SourcePath}..\..\resources\icons\app.ico
UninstallDisplayIcon={app}\{#AppExe}
UninstallDisplayName={#AppName}
OutputDir={#OutputDir}
OutputBaseFilename={#OutputName}
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern

[Files]
Source: "{#DeployDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppExe}"

[Registry]
; Writes nothing; the uninstaller removes the value the app sets for "Start at login"
; (kValueName in src/core/autostart.cpp).
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: none; ValueName: "{#AppName}"; Flags: uninsdeletevalue

[Run]
Filename: "{app}\{#AppExe}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent

[UninstallRun]
; a running app would lock its files
Filename: "{sys}\taskkill.exe"; Parameters: "/f /im {#AppExe}"; Flags: runhidden; RunOnceId: "StopApp"
