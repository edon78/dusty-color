; Dusty Color - Windows installer (built with Inno Setup 6)
[Setup]
AppId={{6D0B6E0E-4B5F-4C55-9A3E-0D5C7C0A51D1}
AppName=Dusty Color
AppVersion=0.1.0
AppPublisher=Dusty Color
DefaultDirName={autopf}\Dusty Color
DisableProgramGroupPage=yes
UninstallDisplayName=Dusty Color
OutputDir=installer_out
OutputBaseFilename=DustyColor-Setup
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Files]
; VST3 plugin -> the folder every DAW scans
Source: "build\DustyColor_artefacts\Release\VST3\Dusty Color.vst3\*"; DestDir: "{commoncf64}\VST3\Dusty Color.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
; Standalone app
Source: "build\DustyColor_artefacts\Release\Standalone\Dusty Color.exe"; DestDir: "{app}"; Flags: ignoreversion
; User guide
Source: "UserGuide.html"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\Dusty Color"; Filename: "{app}\Dusty Color.exe"
Name: "{autoprograms}\Dusty Color User Guide"; Filename: "{app}\UserGuide.html"

[Run]
Filename: "{app}\UserGuide.html"; Description: "Open the user guide"; Flags: postinstall shellexec skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Dusty Color.vst3"
