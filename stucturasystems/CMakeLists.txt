cmake_minimum_required(VERSION 3.15)

qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC ON)

set(SOURCES
        src/main.cpp
        src/Models/ItemModels/ProjectTreeViewItem.h
        src/Models/ItemModels/ProjectTreeViewItem.cpp
        src/Models/Parser/StructuraSystemsParser.cpp
        src/Models/Parser/StructuraSystemsParser.h
        src/Models/Parser/Markdown/MarkdownParser.cpp
        src/Models/Parser/Markdown/MarkdownParser.h
        src/Models/Parser/Markdown/CommonmarkParser/blocks.c
        src/Models/Parser/Markdown/CommonmarkParser/buffer.c
        src/Models/Parser/Markdown/CommonmarkParser/buffer.h
        src/Models/Parser/Markdown/CommonmarkParser/case_fold.inc
        src/Models/Parser/Markdown/CommonmarkParser/chunk.h
        src/Models/Parser/Markdown/CommonmarkParser/cmark.c
        src/Models/Parser/Markdown/CommonmarkParser/cmark.h
        src/Models/Parser/Markdown/CommonmarkParser/cmark_ctype.c
        src/Models/Parser/Markdown/CommonmarkParser/cmark_ctype.h
        src/Models/Parser/Markdown/CommonmarkParser/commonmark.c
        src/Models/Parser/Markdown/CommonmarkParser/entities.inc
        src/Models/Parser/Markdown/CommonmarkParser/houdini.h
        src/Models/Parser/Markdown/CommonmarkParser/houdini_href_e.c
        src/Models/Parser/Markdown/CommonmarkParser/houdini_html_e.c
        src/Models/Parser/Markdown/CommonmarkParser/houdini_html_u.c
        src/Models/Parser/Markdown/CommonmarkParser/html.c
        src/Models/Parser/Markdown/CommonmarkParser/inlines.c
        src/Models/Parser/Markdown/CommonmarkParser/inlines.h
        src/Models/Parser/Markdown/CommonmarkParser/iterator.h
        src/Models/Parser/Markdown/CommonmarkParser/iterator.c
        src/Models/Parser/Markdown/CommonmarkParser/latex.c
        src/Models/Parser/Markdown/CommonmarkParser/node.c
        src/Models/Parser/Markdown/CommonmarkParser/node.h
        src/Models/Parser/Markdown/CommonmarkParser/man.c
        src/Models/Parser/Markdown/CommonmarkParser/parser.h
        src/Models/Parser/Markdown/CommonmarkParser/references.c
        src/Models/Parser/Markdown/CommonmarkParser/references.h
        src/Models/Parser/Markdown/CommonmarkParser/render.c
        src/Models/Parser/Markdown/CommonmarkParser/render.h
        src/Models/Parser/Markdown/CommonmarkParser/scanners.c
        src/Models/Parser/Markdown/CommonmarkParser/scanners.h
        src/Models/Parser/Markdown/CommonmarkParser/scanners.re
        src/Models/Parser/Markdown/CommonmarkParser/utf8.c
        src/Models/Parser/Markdown/CommonmarkParser/utf8.h
        src/Models/Parser/Markdown/CommonmarkParser/xml.c
        icons/Symbols.qrc
        fonts/Fonts.qrc
        ../packaging/icons/appicon.qrc
        docs/Docs.qrc
        src/Models/Libraries/CodeScanner.cpp
        src/Models/Libraries/CodeScanner.h
        src/Models/Libraries/DocumentWorkspace.cpp
        src/Models/Libraries/DocumentWorkspace.h
        src/Models/Libraries/LibraryWorkspace.cpp
        src/Models/Libraries/LibraryWorkspace.h
        src/Models/Libraries/RemoteLibraries.cpp
        src/Models/Libraries/RemoteLibraries.h
        src/Models/Libraries/WorkspaceConfig.cpp
        src/Models/Libraries/WorkspaceConfig.h
        src/Models/RemoteSettings.cpp
        src/Models/RemoteSettings.h
        src/Models/ServerKey.h
        src/Models/SettingsModel.cpp
        src/Models/SettingsModel.h
        src/Models/SettingsMigration.cpp
        src/Models/SettingsMigration.h
        src/Services/CredentialStore.h
        src/Services/CredentialStore.cpp
        src/Services/BECommunicationService.h
        src/Services/BECommunicationService.cpp
        src/Services/CommitDelta.h
        src/Services/CommitDelta.cpp
        src/Services/PagedRequest.h
        src/Services/PagedRequest.cpp
        src/Services/entities/DigitalTwin.h
        src/Services/entities/DigitalTwin.cpp
        src/Services/entities/DigitalTwinRequest.h
        src/Services/entities/DigitalTwinRequest.cpp)


qt_add_executable(StructuraSystems ${SOURCES})

set_source_files_properties(qml/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# NO_GENERATE_QTCONF: since Qt 6.12 the generated qt.conf part depends on the ${target}_qmlimportscan target,
# which the Qt6::Qml deploy finalizer creates. The Conan generated Qt6 config never registers that finalizer
# (Qt6QmlConfigExtras.cmake checks __qt_Qml_targets_file_included), so the target is missing and the build fails.
# The module lives in the executable itself and has no QML module dependencies, so no qt.conf is needed
# (Qt <= 6.11 did not generate one for it either).
qt_add_qml_module(StructuraSystems
        URI StructuraSystems
        VERSION 1.0
        NO_GENERATE_QTCONF
        QML_FILES
            qml/Main.qml
            qml/Theme.qml
            qml/components/ActionCard.qml
            qml/components/AppDialog.qml
            qml/components/AppToolTip.qml
            qml/components/TooltipLabel.qml
            qml/components/TooltipSurface.qml
            qml/components/AppMenu.qml
            qml/components/BranchChip.qml
            qml/components/ButtonBase.qml
            qml/components/Chip.qml
            qml/components/FocusRing.qml
            qml/components/DialogFooter.qml
            qml/components/Icon.qml
            qml/components/IconToolButton.qml
            qml/components/EmptyState.qml
            qml/components/ExtendedFab.qml
            qml/components/FilterField.qml
            qml/components/FilledButton.qml
            qml/components/StateLayer.qml
            qml/components/TextButton.qml
            qml/components/TonalButton.qml
            qml/components/InsertDivider.qml
            qml/components/LanguageChip.qml
            qml/components/ListItemBackground.qml
            qml/components/LibrarySettings.qml
            qml/components/LineNumberGutter.qml
            qml/components/LanguageMenu.qml
            qml/components/NavigationRail.qml
            qml/components/NavRailItem.qml
            qml/components/CompletionPopup.qml
            qml/components/ConfirmDeleteDialog.qml
            qml/components/ProjectList.qml
            qml/components/ProjectTree.qml
            qml/components/RemoteChip.qml
            qml/components/RemoteSettingsList.qml
            qml/components/SegmentedControl.qml
            qml/components/Snackbar.qml
            qml/views/DetachedBanner.qml
            qml/views/DigitalTwinPane.qml
            qml/views/HistoryPanel.qml
            qml/views/EditorView.qml
            qml/views/EditorPane.qml
            qml/views/ElementCard.qml
            qml/views/ExplorerPane.qml
            qml/views/OnlinePane.qml
            qml/views/ProblemsSheet.qml
            qml/views/StartPage.qml
            qml/views/StatusBar.qml
            qml/dialogs/AboutDialog.qml
            qml/dialogs/AddUsageDialog.qml
            qml/dialogs/CloseDocumentDialog.qml
            qml/dialogs/CommitDialog.qml
            qml/dialogs/DetailsDialog.qml
            qml/dialogs/DiscardChangesDialog.qml
            qml/dialogs/DigitalTwinWizard.qml
            qml/dialogs/LibraryLevelDialog.qml
            qml/dialogs/NewBranchDialog.qml
            qml/dialogs/NewProjectDialog.qml
            qml/dialogs/QuitDialog.qml
            qml/dialogs/RemoteDialog.qml
            qml/dialogs/SettingsDialog.qml
            qml/diagram/DiagramWindow.qml
            qml/diagram/DiagramEditorView.qml
            qml/diagram/DiagramTabHost.qml
            qml/diagram/DiagramTabBar.qml
            qml/diagram/DiagramCanvas.qml
            qml/diagram/NodeDelegate.qml
            qml/diagram/ToolPalette.qml
            qml/diagram/EdgeKindMenu.qml
            qml/diagram/BlockStateBar.qml
            qml/diagram/ElementEditDialog.qml
            qml/diagram/TypeField.qml
            qml/diagram/EdgeEditDialog.qml
            qml/diagram/DiagramPreview.qml
            qml/diagram/ParametricCanvas.qml
            qml/diagram/ParametricNode.qml
            qml/diagram/BehaviorCanvas.qml
            qml/diagram/BehaviorNode.qml
            qml/diagram/UseCaseCanvas.qml
            qml/diagram/UseCaseNode.qml
            qml/diagram/GroupEditDialog.qml
            qml/diagram/SequenceCanvas.qml
            qml/diagram/SequenceNode.qml
        RESOURCES
            qml/diagram/diagram-editor.png
        SOURCES
            src/ViewModels/SysMLHighlighter.cpp
            src/ViewModels/SysMLHighlighter.h
            src/ViewModels/CodeEditAssist.cpp
            src/ViewModels/CodeEditAssist.h
            src/ViewModels/LanguageKeywords.cpp
            src/ViewModels/LanguageKeywords.h
            src/ViewModels/CompletionEngine.cpp
            src/ViewModels/CompletionEngine.h
            src/ViewModels/CompletionController.cpp
            src/ViewModels/CompletionController.h
            src/ViewModels/AppController.cpp
            src/ViewModels/AppController.h
            src/ViewModels/BranchListModel.cpp
            src/ViewModels/BranchListModel.h
            src/ViewModels/RecentProjectsModel.cpp
            src/ViewModels/RecentProjectsModel.h
            src/ViewModels/CommitHistoryModel.cpp
            src/ViewModels/CommitHistoryModel.h
            src/ViewModels/DigitalTwinProjectModel.cpp
            src/ViewModels/DigitalTwinProjectModel.h
            src/ViewModels/DocumentModel.cpp
            src/ViewModels/DocumentModel.h
            src/ViewModels/OpenDocumentsModel.cpp
            src/ViewModels/OpenDocumentsModel.h
            src/ViewModels/ElementTreeModel.cpp
            src/ViewModels/ElementTreeModel.h
            src/ViewModels/ProblemListModel.cpp
            src/ViewModels/ProblemListModel.h
            src/ViewModels/ProjectFilterModel.cpp
            src/ViewModels/ProjectFilterModel.h
            src/ViewModels/LibraryController.cpp
            src/ViewModels/LibraryController.h
            src/ViewModels/LibraryWarmUpStatus.cpp
            src/ViewModels/LibraryWarmUpStatus.h
            src/ViewModels/LocalProjectTreeModel.cpp
            src/ViewModels/LocalProjectTreeModel.h
            src/ViewModels/RemoteListModel.cpp
            src/ViewModels/RemoteListModel.h
            src/ViewModels/SettingsController.cpp
            src/ViewModels/SettingsController.h
            src/Models/ItemModels/ProjectItemModel.cpp
            src/Models/ItemModels/ProjectItemModel.h
            src/ViewModels/Diagram/DiagramTypes.h
            src/ViewModels/Diagram/DiagramGeometry.h
            src/ViewModels/Diagram/SysMLBlockTarget.h
            src/ViewModels/Diagram/DocumentBlockTarget.cpp
            src/ViewModels/Diagram/DocumentBlockTarget.h
            src/ViewModels/Diagram/DiagramNodeModel.cpp
            src/ViewModels/Diagram/DiagramNodeModel.h
            src/ViewModels/Diagram/DiagramEdgeModel.cpp
            src/ViewModels/Diagram/DiagramEdgeModel.h
            src/ViewModels/Diagram/DiagramController.cpp
            src/ViewModels/Diagram/DiagramController.h
            src/ViewModels/Diagram/DiagramEditorModel.cpp
            src/ViewModels/Diagram/DiagramEditorModel.h
            src/ViewModels/Diagram/EdgeLayerItem.cpp
            src/ViewModels/Diagram/EdgeLayerItem.h
            src/ViewModels/Diagram/DiagramPreviewModel.cpp
            src/ViewModels/Diagram/DiagramPreviewModel.h
            src/ViewModels/Diagram/ParametricController.cpp
            src/ViewModels/Diagram/ParametricController.h
            src/ViewModels/Diagram/BehaviorController.cpp
            src/ViewModels/Diagram/BehaviorController.h
            src/ViewModels/Diagram/UseCaseController.cpp
            src/ViewModels/Diagram/UseCaseController.h
            src/ViewModels/Diagram/SequenceController.cpp
            src/ViewModels/Diagram/SequenceController.h)



# The QML type registration and moc include the ViewModel headers by their plain file name.
target_include_directories(StructuraSystems PUBLIC
        "${CMAKE_CURRENT_BINARY_DIR}/"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/ViewModels"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/Models/ItemModels"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/ViewModels/Diagram")

target_link_libraries(StructuraSystems PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
        Qt6::Concurrent
        md4c::md4c
        sysmllib::sysmllib
        yaml-cpp::yaml-cpp
        Qt6Keychain::Qt6Keychain
        StructuraDiagramCore)

# The sysmllib headers (KerMLLexer.h, used by the highlighter) include antlr4-runtime.h; the Conan package does not
# pass the ANTLR headers on, so the runtime required in conanfile.py is linked directly.
find_package(antlr4-runtime QUIET)
if(TARGET antlr4_shared)
    target_link_libraries(StructuraSystems PUBLIC antlr4_shared)
elseif(TARGET antlr4_static)
    target_link_libraries(StructuraSystems PUBLIC antlr4_static)
endif()

# Core of the graphical diagram editor (plain C++20, no Qt). Its unit tests are added by the top-level CMakeLists.txt
# (RUN_TESTS) together with the other tests.
add_subdirectory(src/Diagram)

# The version is shown by QCoreApplication::applicationVersion().
target_compile_definitions(StructuraSystems PRIVATE STRUCTURA_VERSION_STRING="${STRUCTURA_VERSION}")

if(WIN32 OR APPLE)
set_target_properties(StructuraSystems PROPERTIES
        WIN32_EXECUTABLE ON
        MACOSX_BUNDLE ON
)
endif()

file(GLOB_RECURSE _source_list *.cpp* *.h* *.hpp*)
foreach(_source IN ITEMS ${_source_list})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}" "" _group_path "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()


if(MSVC)
    target_compile_options(StructuraSystems PRIVATE /W4 /WX- /bigobj)
elseif (UNIX AND NOT APPLE)
    target_compile_options(StructuraSystems PRIVATE -Wall -Wextra -Wpedantic -Werror)
else ()
    target_compile_options(StructuraSystems PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
