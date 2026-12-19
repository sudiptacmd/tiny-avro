Unicode true
!include "MUI2.nsh"
!include "x64.nsh"
Name "tiny-avro"
OutFile "../target/tiny-avro-setup-x64.exe"
RequestExecutionLevel user
InstallDir "$LOCALAPPDATA\Programs\tiny-avro"
SetCompressor /SOLID lzma
!define MUI_ICON "../assets/tiny-avro.ico"
!define MUI_UNICON "../assets/tiny-avro.ico"
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\tiny-avro"
VIProductVersion "0.1.0.0"
VIAddVersionKey "ProductName" "tiny-avro"
VIAddVersionKey "FileDescription" "tiny-avro keyboard setup"
VIAddVersionKey "FileVersion" "0.1.0"
VIAddVersionKey "LegalCopyright" "Sudipta Goswami"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\tiny-avro.exe"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK "tiny-avro requires 64-bit Windows."
    Abort
  ${EndIf}
FunctionEnd

Section "Install"
  SetOutPath "$INSTDIR"
  File "../target/tiny-avro.exe"
  File "../LICENSE"
  File "../NOTICE.md"
  SetOutPath "$INSTDIR\licenses"
  File "../licenses/*.txt"
  SetOutPath "$INSTDIR"
  SetOverwrite off
  File "../settings.ini"
  SetOverwrite on
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateShortcut "$SMPROGRAMS\tiny-avro.lnk" "$INSTDIR\tiny-avro.exe"
  WriteRegStr HKCU "${KEY}" "DisplayName" "tiny-avro"
  WriteRegStr HKCU "${KEY}" "DisplayVersion" "0.1.0"
  WriteRegStr HKCU "${KEY}" "Publisher" "Sudipta Goswami"
  WriteRegStr HKCU "${KEY}" "DisplayIcon" "$INSTDIR\tiny-avro.exe"
  WriteRegStr HKCU "${KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegStr HKCU "${KEY}" "URLInfoAbout" "https://github.com/sudiptacmd/tiny-avro"
  WriteRegDWORD HKCU "${KEY}" "NoModify" 1
  WriteRegDWORD HKCU "${KEY}" "NoRepair" 1
SectionEnd

Section "Uninstall"
  FindWindow $0 "TinyAvro" "tiny-avro"
  ${If} $0 != 0
    MessageBox MB_OK "Quit tiny-avro from the tray before uninstalling."
    Abort
  ${EndIf}
  Delete "$SMPROGRAMS\tiny-avro.lnk"
  Delete "$INSTDIR\tiny-avro.exe"
  Delete "$INSTDIR\LICENSE"
  Delete "$INSTDIR\NOTICE.md"
  Delete "$INSTDIR\licenses\llvm-mingw.txt"
  Delete "$INSTDIR\licenses\noto-bengali.txt"
  Delete "$INSTDIR\licenses\okkhor.txt"
  Delete "$INSTDIR\licenses\phf.txt"
  Delete "$INSTDIR\licenses\poriborton.txt"
  Delete "$INSTDIR\licenses\siphasher.txt"
  RMDir "$INSTDIR\licenses"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKCU "${KEY}"
SectionEnd
