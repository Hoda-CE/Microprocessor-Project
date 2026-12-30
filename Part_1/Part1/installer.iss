[Setup]
AppName=CPU Architecture Analyzer
AppVersion=1.0
DefaultDirName={autopf}\CPU Architecture Analyzer
DefaultGroupName=CPU Architecture Analyzer
OutputDir=installer_output
OutputBaseFilename=setup
Compression=lzma
SolidCompression=yes
ArchitecturesAllowed=x86compatible
PrivilegesRequired=lowest

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional icons:"

[Files]
Source: "build\CPU_Analyzer.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\CPU Architecture Analyzer"; Filename: "{app}\CPU_Analyzer.exe"
Name: "{autodesktop}\CPU Architecture Analyzer"; Filename: "{app}\CPU_Analyzer.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\CPU_Analyzer.exe"; Description: "Launch CPU Architecture Analyzer"; Flags: nowait postinstall skipifsilent
