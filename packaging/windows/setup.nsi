; The Windows installer of Spark Build. See external/SPARK3D/packaging/windows/common.nsh.

!define APP "Spark Build"
!define PROGRAM "SparkBuild.exe"
!define ABOUT "Spark Build is a program for buildings: plans, drawings, checks and IFC files."
!define PUBLISHER "Spark Build contributors"
!include "..\..\external\SPARK3D\packaging\windows\common.nsh"

!define OWN_KEY "${CLASSES}\Applications\SparkBuild.exe"

!macro WaitUntilClosed FOLDER
    !insertmacro WaitForProgram "${FOLDER}" "${PROGRAM}" MB_RETRYCANCEL \
        "Spark Build is open. Save your work, close it, and choose Retry." IDCANCEL IDRETRY
    ; The programs that it starts for its work
    !define /redef HELPER_TEXT "Spark Build is still calculating. Wait until it is done and choose Retry."
    !insertmacro WaitForProgram "${FOLDER}" "spark3d-bim.exe" MB_RETRYCANCEL "${HELPER_TEXT}" IDCANCEL IDRETRY
    !insertmacro WaitForProgram "${FOLDER}" "spark3d-dwg.exe" MB_RETRYCANCEL "${HELPER_TEXT}" IDCANCEL IDRETRY
    !insertmacro WaitForProgram "${FOLDER}" "spark3d-circuit.exe" MB_RETRYCANCEL "${HELPER_TEXT}" IDCANCEL IDRETRY
    !insertmacro WaitForProgram "${FOLDER}" "spark3d-aerodynamics.exe" MB_RETRYCANCEL "${HELPER_TEXT}" IDCANCEL IDRETRY
    !insertmacro WaitForProgram "${FOLDER}\toolchains\calculix" "ccx.exe" MB_RETRYCANCEL "${HELPER_TEXT}" IDCANCEL IDRETRY
    ; It goes on for a while after Spark Build is closed, or all the time when other computers use it.
    !insertmacro WaitForProgram "${FOLDER}" "spark3d-pdm-server.exe" MB_YESNO \
        "The server of a vault is running on this computer. Stop it now?$\r$\n$\r$\nThe files in the vault stay. If other computers use this vault, they lose the connection until the server is started again." IDNO IDYES
!macroend

Section "Spark Build" SectionProgram
    SectionIn RO
    SetShellVarContext current
    !insertmacro PutFiles

    ; A double-click on a file opens Spark Build only when no other program has that kind of file, such as Spark Designer.
    !macro AddFileType EXTENSION CLASS NAME
        WriteRegStr HKCU "${CLASSES}\${CLASS}" "" "${NAME}"
        WriteRegStr HKCU "${CLASSES}\${CLASS}\DefaultIcon" "" "$INSTDIR\${PROGRAM},0"
        WriteRegStr HKCU "${CLASSES}\${CLASS}\shell\open\command" "" '"$INSTDIR\${PROGRAM}" "%1"'
        WriteRegStr HKCU "${CLASSES}\.${EXTENSION}\OpenWithProgids" "${CLASS}" ""
        ReadRegStr $0 HKCR ".${EXTENSION}" ""
        ${If} $0 == ""
            WriteRegStr HKCU "${CLASSES}\.${EXTENSION}" "" "${CLASS}"
        ${EndIf}
    !macroend
    !insertmacro AddFileType "ifc" "SparkBuild.Ifc" "IFC Building Model"
    !insertmacro AddFileType "SPARK" "SparkBuild.Document" "Spark Designer Document"

    ; "Open with" offers it for these.
    WriteRegStr HKCU "${OWN_KEY}" "FriendlyAppName" "Spark Build"
    WriteRegStr HKCU "${OWN_KEY}\shell\open\command" "" '"$INSTDIR\${PROGRAM}" "%1"'
    !macro OfferFor EXTENSION
        WriteRegStr HKCU "${OWN_KEY}\SupportedTypes" ".${EXTENSION}" ""
    !macroend
    !insertmacro OfferFor "ifc"
    !insertmacro OfferFor "SPARK"
    !insertmacro OfferFor "step"
    !insertmacro OfferFor "stp"

    !insertmacro ListForUninstalling
    Call TellWindows
    Call GetRuntime
SectionEnd

!insertmacro DesktopShortcutAndStart

Section "Uninstall"
    SetShellVarContext current
    !insertmacro WaitUntilClosed "$INSTDIR"
    !insertmacro RemoveFiles

    DeleteRegKey HKCU "${OWN_KEY}"
    !macro RemoveFileType EXTENSION CLASS
        DeleteRegKey HKCU "${CLASSES}\${CLASS}"
        DeleteRegValue HKCU "${CLASSES}\.${EXTENSION}\OpenWithProgids" "${CLASS}"
        ReadRegStr $0 HKCU "${CLASSES}\.${EXTENSION}" ""
        ${If} $0 == "${CLASS}"
            DeleteRegValue HKCU "${CLASSES}\.${EXTENSION}" ""
        ${EndIf}
        DeleteRegKey /ifempty HKCU "${CLASSES}\.${EXTENSION}\OpenWithProgids"
        DeleteRegKey /ifempty HKCU "${CLASSES}\.${EXTENSION}"
    !macroend
    !insertmacro RemoveFileType "ifc" "SparkBuild.Ifc"
    !insertmacro RemoveFileType "SPARK" "SparkBuild.Document"
    DeleteRegKey HKCU "${UNINSTALL_KEY}"
    Call un.TellWindows
SectionEnd
