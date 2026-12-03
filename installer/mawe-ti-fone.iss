#ifndef AppName
  #define AppName "MAWE TI Fone"
#endif
#ifndef AppCompany
  #define AppCompany "MAWE TI - mawe.com.br"
#endif
#ifndef AppURL
  #define AppURL "https://mawe.com.br/"
#endif
#define AppVersion "3.23.7"
#define AppExeName "MAWE-TI-Fone.exe"

[Setup]
AppId={{8F6C2C4E-4C1A-4E9B-9E3A-MAWETIFONE01}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppCompany}
AppPublisherURL={#AppURL}
AppSupportURL=https://suporte.mawe.com.br/
DefaultDirName={autopf}\MAWE TI Fone
DefaultGroupName={#AppName}
AllowNoIcons=yes
OutputDir=..\release
OutputBaseFilename=Setup-MAWE-TI-Fone
SetupIconFile=..\microsip\res\microsip.ico
UninstallDisplayIcon={app}\{#AppExeName}
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog commandline

[Languages]
Name: "brazilianportuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"

[Tasks]
Name: "desktopicon"; Description: "Criar atalho na Área de Trabalho"; GroupDescription: "Atalhos adicionais:"
Name: "startup"; Description: "Iniciar automaticamente com o Windows"; GroupDescription: "Opções de inicialização:"

[Files]
Source: "..\release\MAWE-TI-Fone\MAWE-TI-Fone.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\release\MAWE-TI-Fone\langpack_ptbr.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\release\MAWE-TI-Fone\microsip.ini"; DestDir: "{app}"; Flags: onlyifdoesntexist

[Icons]
Name: "{group}\{#AppName}"; Filename: "{app}\{#AppExeName}"
Name: "{group}\Desinstalar {#AppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Registry]
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "MAWETIFone"; ValueData: """{app}\{#AppExeName}"" /minimized"; Flags: uninsdeletevalue; Tasks: startup

[Run]
Filename: "{app}\{#AppExeName}"; Description: "Abrir {#AppName} agora"; Flags: nowait postinstall skipifsilent
