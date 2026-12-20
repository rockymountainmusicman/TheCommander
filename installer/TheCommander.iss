; Inno Setup script, built by the CI workflow (see .github/workflows/build.yml)
[Setup]
AppId={{A71D3B58-2E64-4C9F-B0D7-83F5E12A6C49}
AppName=TheCommander
AppVersion=0.1.0
AppPublisher=uFx
DefaultDirName={autopf}\TheCommander
DisableProgramGroupPage=yes
SourceDir=..
OutputDir=installer\Output
OutputBaseFilename=TheCommander-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 plugin"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Standalone application"; Types: full

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut for the standalone app"; Components: standalone

[Files]
Source: "dist\VST3\TheCommander.vst3\*"; DestDir: "{commoncf64}\VST3\TheCommander.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion; Components: vst3
Source: "dist\Standalone\TheCommander.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist; Components: standalone

[Icons]
Name: "{autoprograms}\TheCommander"; Filename: "{app}\TheCommander.exe"; Components: standalone
Name: "{autodesktop}\TheCommander"; Filename: "{app}\TheCommander.exe"; Components: standalone; Tasks: desktopicon
