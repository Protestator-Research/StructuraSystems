cmake_minimum_required(VERSION 3.15)

# Qt Test is used (not GTest): Qt is already a dependency of the project, and the code under test uses Qt types
# (QString, QDir, QFile). The tests only link the library resolution code, not the QML application.
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(SRC "${CMAKE_CURRENT_SOURCE_DIR}/../src")

# The Markdown parser (cmark) reads the code blocks of .md library files.
file(GLOB CMARK_SOURCES "${SRC}/Models/Parser/Markdown/CommonmarkParser/*.c")
list(FILTER CMARK_SOURCES EXCLUDE REGEX "main\\.c$")

# (The standard library comes from sysmllib: StandardLibraryResources.h, no resource file here.)
qt_add_executable(LibraryWorkspaceTests
        tst_LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/CodeScanner.h
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.h
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.h
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.h
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.h
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        # DocumentWorkspace builds the name index of the code completion.
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        # The communication with the server (the project usages are read from and written to commits).
        ${SRC}/Services/BECommunicationService.cpp
        ${SRC}/Services/BECommunicationService.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp
        ${CMARK_SOURCES})

target_link_libraries(LibraryWorkspaceTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib
        nlohmann_json::nlohmann_json)

add_test(NAME LibraryWorkspaceTests COMMAND LibraryWorkspaceTests)
# Parsing the standard library takes about a minute in a debug build.
set_tests_properties(LibraryWorkspaceTests PROPERTIES TIMEOUT 900)

# Benchmark of DocumentWorkspace (warm-up, first update, update after a change, name index). Not a test: no add_test, run it by hand.
qt_add_executable(DocumentWorkspaceBenchmark
        tst_DocumentWorkspaceBenchmark.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/CodeScanner.h
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.h
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.h
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.h
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.h
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/BECommunicationService.cpp
        ${SRC}/Services/BECommunicationService.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp
        ${CMARK_SOURCES})

target_link_libraries(DocumentWorkspaceBenchmark PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib
        nlohmann_json::nlohmann_json)

# DocumentWorkspace::warmUp(): steps, progress, isWarm(), cancellation. Loads the standard library several times (about 7 s each in a debug build).
qt_add_executable(WarmUpTests
        tst_WarmUp.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/CodeScanner.h
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.h
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.h
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.h
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.h
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/BECommunicationService.cpp
        ${SRC}/Services/BECommunicationService.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp
        ${CMARK_SOURCES})

target_link_libraries(WarmUpTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib
        nlohmann_json::nlohmann_json)

add_test(NAME WarmUpTests COMMAND WarmUpTests)
set_tests_properties(WarmUpTests PROPERTIES TIMEOUT 900)

# Synchronisation with the server (SysML v2 API): delta commits, branches without head and pagination. The answers of the server are
# faked, so no network is needed. The online DocumentModel is part of the test to check that a branch without head can be opened.
qt_add_executable(OnlineSyncTests
        tst_OnlineSync.cpp
        ${SRC}/Services/BECommunicationService.cpp
        # Which fingerprint a connection gets, what the check of a certificate means for a login, the data of the certificate dialog.
        ${SRC}/Services/CertificatePolicy.cpp
        ${SRC}/Services/CertificatePolicy.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp)

target_link_libraries(OnlineSyncTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib)

add_test(NAME OnlineSyncTests COMMAND OnlineSyncTests)
set_tests_properties(OnlineSyncTests PROPERTIES TIMEOUT 120)

# The online DocumentModel: a project without commits is an empty document, opening and committing changes nothing.
find_package(yaml-cpp REQUIRED)
qt_add_executable(OnlineDocumentTests
        tst_OnlineDocument.cpp
        ${SRC}/ViewModels/DocumentModel.cpp
        ${SRC}/ViewModels/MermaidCheck.cpp
        ${SRC}/ViewModels/ProblemMarks.cpp
        ${SRC}/ViewModels/DocumentSearch.cpp
        ${SRC}/ViewModels/ElementTreeModel.cpp
        ${SRC}/ViewModels/ProblemListModel.cpp
        # The names of the model for the code completion (DocumentWorkspace builds the index, DocumentModel keeps it).
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/DocumentMerge.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Parser/StructuraSystemsParser.cpp
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${CMARK_SOURCES})

# The headers of the view models use the QML registration macros, but nothing of QtQml is needed at run time. Linking Qt6::Qml
# would scan the sources for QML imports, so only its headers are used.
target_include_directories(OnlineDocumentTests PRIVATE $<TARGET_PROPERTY:Qt6::Qml,INTERFACE_INCLUDE_DIRECTORIES>)

target_link_libraries(OnlineDocumentTests PRIVATE
        Qt6::Core
        Qt6::Test
        yaml-cpp::yaml-cpp
        sysmllib::sysmllib
        md4c::md4c
        StructuraMermaid::Core)

add_test(NAME OnlineDocumentTests COMMAND OnlineDocumentTests)
set_tests_properties(OnlineDocumentTests PROPERTIES TIMEOUT 120)

# The Mermaid cards of the DocumentModel; the same sources as OnlineDocumentTests.
get_target_property(MERMAID_TEST_SOURCES OnlineDocumentTests SOURCES)
list(FILTER MERMAID_TEST_SOURCES EXCLUDE REGEX "tst_OnlineDocument\\.cpp$")
qt_add_executable(MermaidTests tst_Mermaid.cpp ${MERMAID_TEST_SOURCES})
target_include_directories(MermaidTests PRIVATE $<TARGET_PROPERTY:Qt6::Qml,INTERFACE_INCLUDE_DIRECTORIES>)
target_link_libraries(MermaidTests PRIVATE $<TARGET_PROPERTY:OnlineDocumentTests,LINK_LIBRARIES>)
add_test(NAME MermaidTests COMMAND MermaidTests)
set_tests_properties(MermaidTests PROPERTIES TIMEOUT 120)

# The list of the open documents: the order of the entries and their last-used counter (tabs that overflow the tab bar).
qt_add_executable(OpenDocumentsModelTests
        tst_OpenDocumentsModel.cpp
        ${SRC}/ViewModels/OpenDocumentsModel.cpp
        ${SRC}/ViewModels/OpenDocumentsModel.h
        ${SRC}/ViewModels/DocumentModel.cpp
        ${SRC}/ViewModels/MermaidCheck.cpp
        ${SRC}/ViewModels/ProblemMarks.cpp
        ${SRC}/ViewModels/DocumentSearch.cpp
        ${SRC}/ViewModels/ElementTreeModel.cpp
        ${SRC}/ViewModels/ProblemListModel.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Parser/StructuraSystemsParser.cpp
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Models/Libraries/DocumentMerge.cpp
        ${CMARK_SOURCES})

# Only the headers of QtQml are needed for the QML registration macros, see OnlineDocumentTests.
target_include_directories(OpenDocumentsModelTests PRIVATE $<TARGET_PROPERTY:Qt6::Qml,INTERFACE_INCLUDE_DIRECTORIES>)

target_link_libraries(OpenDocumentsModelTests PRIVATE
        Qt6::Core
        Qt6::Test
        yaml-cpp::yaml-cpp
        sysmllib::sysmllib
        md4c::md4c
        StructuraMermaid::Core)

add_test(NAME OpenDocumentsModelTests COMMAND OpenDocumentsModelTests)
set_tests_properties(OpenDocumentsModelTests PROPERTIES TIMEOUT 120)

# The search in a document: the hits in the bodies and in the parsed elements (plain text logic), and the model of the hits that follows the
# DocumentModel.
qt_add_executable(DocumentSearchTests
        tst_DocumentSearch.cpp
        ${SRC}/ViewModels/DocumentSearch.cpp
        ${SRC}/ViewModels/DocumentSearch.h
        ${SRC}/ViewModels/DocumentSearchModel.cpp
        ${SRC}/ViewModels/DocumentSearchModel.h
        ${SRC}/ViewModels/DocumentModel.cpp
        ${SRC}/ViewModels/MermaidCheck.cpp
        ${SRC}/ViewModels/ProblemMarks.cpp
        ${SRC}/ViewModels/ElementTreeModel.cpp
        ${SRC}/ViewModels/ProblemListModel.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Parser/StructuraSystemsParser.cpp
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Models/Libraries/DocumentMerge.cpp
        ${CMARK_SOURCES})

# Only the headers of QtQml are needed for the QML registration macros, see OnlineDocumentTests.
target_include_directories(DocumentSearchTests PRIVATE $<TARGET_PROPERTY:Qt6::Qml,INTERFACE_INCLUDE_DIRECTORIES>)

target_link_libraries(DocumentSearchTests PRIVATE
        Qt6::Core
        Qt6::Test
        yaml-cpp::yaml-cpp
        sysmllib::sysmllib
        md4c::md4c
        StructuraMermaid::Core)

add_test(NAME DocumentSearchTests COMMAND DocumentSearchTests)
set_tests_properties(DocumentSearchTests PROPERTIES TIMEOUT 120)

# The editing help of the code editor (indentation, bracket pairs, tab handling) is pure text logic.
qt_add_executable(CodeEditAssistTests
        tst_CodeEditAssist.cpp
        ${SRC}/ViewModels/CodeEditAssist.cpp
        ${SRC}/ViewModels/CodeEditAssist.h)        

# Only the headers of QtQml are needed for the QML registration macros, see OnlineDocumentTests.
target_include_directories(CodeEditAssistTests PRIVATE $<TARGET_PROPERTY:Qt6::Qml,INTERFACE_INCLUDE_DIRECTORIES>)

target_link_libraries(CodeEditAssistTests PRIVATE
        Qt6::Core
        Qt6::Test)

add_test(NAME CodeEditAssistTests COMMAND CodeEditAssistTests)
set_tests_properties(CodeEditAssistTests PROPERTIES TIMEOUT 60)

# The code completion: pure text logic (context analysis, filtering, snippets, name index). The keywords come from the ANTLR lexers of
# sysmllib, so no QtQml is needed.
qt_add_executable(CompletionEngineTests
        tst_CompletionEngine.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/CompletionEngine.h
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/ViewModels/LanguageKeywords.h
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h)

target_link_libraries(CompletionEngineTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib)

add_test(NAME CompletionEngineTests COMMAND CompletionEngineTests)
set_tests_properties(CompletionEngineTests PROPERTIES TIMEOUT 60)

# The standard library of sysmllib in the text and in the XMI format: the same diagnostics and names for a set of documents. Loads both
# formats (parsing the text takes about a minute in a debug build).
qt_add_executable(StandardFormatTests
        tst_StandardFormat.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/CodeScanner.h
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.h
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.h
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.h
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.h
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/BECommunicationService.cpp
        ${SRC}/Services/BECommunicationService.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${CMARK_SOURCES})

target_link_libraries(StandardFormatTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib
        nlohmann_json::nlohmann_json)

add_test(NAME StandardFormatTests COMMAND StandardFormatTests)
set_tests_properties(StandardFormatTests PROPERTIES TIMEOUT 900)

# The name index in two stages (libraries and document) against the flat index.
qt_add_executable(NameIndexStageTests
        tst_NameIndexStages.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/CompletionEngine.h
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/ViewModels/LanguageKeywords.h
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h)

target_link_libraries(NameIndexStageTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib)

add_test(NAME NameIndexStageTests COMMAND NameIndexStageTests)
set_tests_properties(NameIndexStageTests PROPERTIES TIMEOUT 60)

# How text blocks of one document relate to each other (continued packages, SysML on KerML, forward references, per-row models).
# Characterization of DocumentWorkspace; uses a tiny standard library, so it is fast.
qt_add_executable(DocumentMergeTests
        tst_DocumentMerge.cpp
        ${SRC}/Models/Libraries/CodeScanner.cpp
        ${SRC}/Models/Libraries/CodeScanner.h
        ${SRC}/Models/Libraries/DocumentWorkspace.cpp
        ${SRC}/Models/Libraries/DocumentWorkspace.h
        ${SRC}/Models/Libraries/LibraryWorkspace.cpp
        ${SRC}/Models/Libraries/LibraryWorkspace.h
        ${SRC}/Models/Libraries/RemoteLibraries.cpp
        ${SRC}/Models/Libraries/RemoteLibraries.h
        ${SRC}/Models/Libraries/WorkspaceConfig.cpp
        ${SRC}/Models/Libraries/WorkspaceConfig.h
        ${SRC}/Models/Parser/Markdown/MarkdownParser.cpp
        ${SRC}/ViewModels/CompletionEngine.cpp
        ${SRC}/ViewModels/LanguageKeywords.cpp
        ${SRC}/Services/BECommunicationService.cpp
        ${SRC}/Services/BECommunicationService.h
        ${SRC}/Services/CommitDelta.cpp
        ${SRC}/Services/PagedRequest.cpp
        ${SRC}/Services/entities/DigitalTwin.cpp
        ${SRC}/Services/entities/DigitalTwinRequest.cpp
        ${SRC}/Services/DocumentStructure.cpp
        ${SRC}/Services/DocumentStructure.h
        ${CMARK_SOURCES})

target_link_libraries(DocumentMergeTests PRIVATE
        Qt6::Core
        Qt6::Test
        sysmllib::sysmllib
        CURL::libcurl
        nlohmann_json::nlohmann_json)

add_test(NAME DocumentMergeTests COMMAND DocumentMergeTests)
set_tests_properties(DocumentMergeTests PROPERTIES TIMEOUT 120)

# ctest starts the executable without the environment of the Conan build, so the shared libraries it needs (sysmllib and its
# dependencies, Qt) are put on the PATH of the test. The directories come from the variables the Conan CMake generator sets
# for every package (<package>_BIN_DIRS_<CONFIG>); only directories that exist are used.
if(WIN32 AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.22)
    # Only the directories of the configuration that runs the test (ctest -C <config>) are used.
    set(_modifications "")
    get_cmake_property(_all_variables VARIABLES)
    foreach(_variable IN LISTS _all_variables)
        if(_variable MATCHES "_BIN_DIRS_(DEBUG|RELEASE|RELWITHDEBINFO|MINSIZEREL)$")
            string(TOUPPER "${CMAKE_MATCH_1}" _config_key)
            set(_config_name "")
            if(_config_key STREQUAL "DEBUG")
                set(_config_name "Debug")
            elseif(_config_key STREQUAL "RELEASE")
                set(_config_name "Release")
            elseif(_config_key STREQUAL "RELWITHDEBINFO")
                set(_config_name "RelWithDebInfo")
            else()
                set(_config_name "MinSizeRel")
            endif()
            foreach(_dir IN LISTS ${_variable})
                if(IS_DIRECTORY "${_dir}")
                    list(APPEND _modifications "PATH=path_list_prepend:$<$<CONFIG:${_config_name}>:${_dir}>")
                endif()
            endforeach()
        endif()
    endforeach()
    # Qt: <prefix>/lib/cmake/Qt6 -> <prefix>/bin
    get_filename_component(_qt_bin "${Qt6_DIR}/../../../bin" ABSOLUTE)
    if(IS_DIRECTORY "${_qt_bin}")
        list(APPEND _modifications "PATH=path_list_prepend:${_qt_bin}")
    endif()
    list(REMOVE_DUPLICATES _modifications)
    set_tests_properties(LibraryWorkspaceTests OnlineSyncTests OnlineDocumentTests OpenDocumentsModelTests DocumentSearchTests CodeEditAssistTests CompletionEngineTests StandardFormatTests NameIndexStageTests PROPERTIES ENVIRONMENT_MODIFICATION "${_modifications}")
endif()



# The status of the warm-up of the standard library shown in the status bar (texts, progress, hand-over from the warm-up thread).
qt_add_executable(LibraryWarmUpStatusTests
        tst_LibraryWarmUpStatus.cpp
        ${SRC}/ViewModels/LibraryWarmUpStatus.cpp
        ${SRC}/ViewModels/LibraryWarmUpStatus.h)

target_link_libraries(LibraryWarmUpStatusTests PRIVATE
        Qt6::Core
        Qt6::Qml
        Qt6::Test
        sysmllib::sysmllib)

add_test(NAME LibraryWarmUpStatusTests COMMAND LibraryWarmUpStatusTests)

# The list of the recently opened projects: order, de-duplication, the cap, persistence in an INI file.
qt_add_executable(RecentProjectsTests
        tst_RecentProjects.cpp
        ${SRC}/ViewModels/RecentProjectsModel.cpp
        ${SRC}/ViewModels/RecentProjectsModel.h)

target_link_libraries(RecentProjectsTests PRIVATE
        Qt6::Core
        Qt6::Qml
        Qt6::Test)

add_test(NAME RecentProjectsTests COMMAND RecentProjectsTests)

# The saved remotes: migration of the former single connection, persistence, the keychain handling (in-memory store).
qt_add_executable(RemoteSettingsTests
        tst_RemoteSettings.cpp
        ${SRC}/Models/RemoteSettings.cpp
        ${SRC}/Models/RemoteSettings.h
        ${SRC}/Models/ServerKey.h
        ${SRC}/Models/SettingsModel.cpp
        ${SRC}/Models/SettingsModel.h
        # Only the account key is used from it; the tests replace the keychain access with an in-memory store.
        ${SRC}/Services/CredentialStore.cpp
        ${SRC}/Services/CredentialStore.h)

target_link_libraries(RemoteSettingsTests PRIVATE
        Qt6::Core
        Qt6::Test
        Qt6Keychain::Qt6Keychain)

add_test(NAME RemoteSettingsTests COMMAND RemoteSettingsTests)

# The answer of the certificate dialog (exactly one answer per request, nothing for a withdrawn one): the logic is plain QML without
# imports, so it is tested with QQmlEngine (Qt Quick Test is not part of the dependencies).
qt_add_executable(AnswerOnceTests tst_AnswerOnce.cpp)
target_compile_definitions(AnswerOnceTests PRIVATE ANSWER_ONCE_QML="${CMAKE_CURRENT_SOURCE_DIR}/../qml/components/AnswerOnce.qml")
target_link_libraries(AnswerOnceTests PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Test)
add_test(NAME AnswerOnceTests COMMAND AnswerOnceTests)
set_tests_properties(AnswerOnceTests PROPERTIES TIMEOUT 60 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# The code font of rendered Markdown (inline code and code blocks).
qt_add_executable(MarkdownCodeFontTests
        tst_MarkdownCodeFont.cpp
        ${SRC}/ViewModels/MarkdownCodeFont.cpp
        ${SRC}/ViewModels/MarkdownCodeFont.h)

target_link_libraries(MarkdownCodeFontTests PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)

add_test(NAME MarkdownCodeFontTests COMMAND MarkdownCodeFontTests)
set_tests_properties(MarkdownCodeFontTests PROPERTIES TIMEOUT 60 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# The places of errors and warnings in the code cards: the ranges and their underlines in a TextEdit.
qt_add_executable(ProblemMarksTests
        tst_ProblemMarks.cpp
        ${SRC}/ViewModels/ProblemMarks.cpp
        ${SRC}/ViewModels/ProblemMarks.h
        ${SRC}/ViewModels/DocumentSearch.cpp
        ${SRC}/ViewModels/SysMLHighlighter.cpp
        ${SRC}/ViewModels/SysMLHighlighter.h
        ${SRC}/ViewModels/LanguageKeywords.cpp)

target_link_libraries(ProblemMarksTests PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test sysmllib::sysmllib)

add_test(NAME ProblemMarksTests COMMAND ProblemMarksTests)
set_tests_properties(ProblemMarksTests PROPERTIES TIMEOUT 60 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
