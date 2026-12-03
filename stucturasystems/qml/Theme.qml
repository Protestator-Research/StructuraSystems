pragma Singleton

import QtQuick
import QtQuick.Controls.Material
import StructuraSystems

// Single place for colours, metrics and icon locations of the whole UI.
QtObject {
    id: theme

    // ---------------------------------------------------------------- appearance
    readonly property int themeMode: AppController.settings.themeMode
    readonly property bool dark: themeMode === 2
                                 || (themeMode === 0 && Qt.styleHints.colorScheme === Qt.ColorScheme.Dark)
    readonly property int materialTheme: themeMode === 1 ? Material.Light
                                                         : themeMode === 2 ? Material.Dark : Material.System

    // ---------------------------------------------------------------- colour roles (Material Design 3)
    // Generated with Material Color Utilities: seed #0e7c86, scheme Tonal Spot, standard contrast.
    // M3 "on" roles are named textOn<Role>: QML treats a property onX beside a property x as a signal handler.
    // Use them for text and icons on the matching fill.

    // Primary
    readonly property color primary: dark ? "#81d3de" : "#006972"
    readonly property color textOnPrimary: dark ? "#00363b" : "#ffffff"
    readonly property color primaryContainer: dark ? "#004f56" : "#9df0fa"
    readonly property color textOnPrimaryContainer: dark ? "#9df0fa" : "#004f56"

    // Secondary
    readonly property color secondary: dark ? "#b1cbcf" : "#4a6366"
    readonly property color textOnSecondary: dark ? "#1c3437" : "#ffffff"
    readonly property color secondaryContainer: dark ? "#324b4e" : "#cde7eb"
    readonly property color textOnSecondaryContainer: dark ? "#cde7eb" : "#324b4e"

    // Tertiary
    readonly property color tertiary: dark ? "#b8c6ea" : "#515e7d"
    readonly property color textOnTertiary: dark ? "#22304c" : "#ffffff"
    readonly property color tertiaryContainer: dark ? "#394764" : "#d8e2ff"
    readonly property color textOnTertiaryContainer: dark ? "#d8e2ff" : "#394764"

    // Error
    readonly property color error: dark ? "#ffb4ab" : "#ba1a1a"
    readonly property color textOnError: dark ? "#690005" : "#ffffff"
    readonly property color errorContainer: dark ? "#93000a" : "#ffdad6"
    readonly property color textOnErrorContainer: dark ? "#ffdad6" : "#93000a"

    // Surface
    readonly property color surface: dark ? "#0e1415" : "#f5fafb"
    readonly property color textOnSurface: dark ? "#dee4e4" : "#171d1d"
    readonly property color textOnSurfaceVariant: dark ? "#bec8ca" : "#3f484a"
    readonly property color surfaceDim: dark ? "#0e1415" : "#d5dbdc"
    readonly property color surfaceBright: dark ? "#343a3b" : "#f5fafb"
    readonly property color surfaceContainerLowest: dark ? "#090f10" : "#ffffff"
    readonly property color surfaceContainerLow: dark ? "#171d1d" : "#eff5f5"
    readonly property color surfaceContainer: dark ? "#1a2121" : "#e9eff0"
    readonly property color surfaceContainerHigh: dark ? "#252b2c" : "#e3e9ea"
    readonly property color surfaceContainerHighest: dark ? "#303637" : "#dee4e4"

    // Outline
    readonly property color outline: dark ? "#899294" : "#6f797a"
    readonly property color outlineVariant: dark ? "#3f484a" : "#bec8ca"

    // Inverse
    readonly property color inverseSurface: dark ? "#dee4e4" : "#2b3132"
    readonly property color textOnInverseSurface: dark ? "#2b3132" : "#ecf2f2"
    readonly property color inversePrimary: dark ? "#006972" : "#81d3de"

    // Scrim and shadow
    readonly property color scrim: "#000000"
    readonly property color shadow: "#000000"

    // Custom: success
    readonly property color success: dark ? "#64dbb4" : "#006c52"
    readonly property color textOnSuccess: dark ? "#003829" : "#ffffff"
    readonly property color successContainer: dark ? "#00513d" : "#82f8cf"
    readonly property color textOnSuccessContainer: dark ? "#82f8cf" : "#002117"

    // Custom: warning
    readonly property color warning: dark ? "#f9bc49" : "#7d5700"
    readonly property color textOnWarning: dark ? "#422c00" : "#ffffff"
    readonly property color warningContainer: dark ? "#5f4100" : "#ffdeaa"
    readonly property color textOnWarningContainer: dark ? "#ffdeaa" : "#271900"

    // Custom: info
    readonly property color info: dark ? "#69d3ff" : "#006684"
    readonly property color textOnInfo: dark ? "#003546" : "#ffffff"
    readonly property color infoContainer: dark ? "#004d64" : "#bee9ff"
    readonly property color textOnInfoContainer: dark ? "#bee9ff" : "#001f2a"

    // Custom: purple (KerML)
    readonly property color purple: dark ? "#ccbdff" : "#653fd8"
    readonly property color textOnPurple: dark ? "#350097" : "#ffffff"
    readonly property color purpleContainer: dark ? "#4d1dbf" : "#e7deff"
    readonly property color textOnPurpleContainer: dark ? "#e7deff" : "#1f0060"

    // ---------------------------------------------------------------- layout metrics
    readonly property int railWidth: 80
    readonly property int panelWidth: 280
    readonly property int historyWidth: 340
    readonly property int cardMaxWidth: 960

    readonly property string monoFamily: Qt.platform.os === "windows" ? "Consolas"
                                         : Qt.platform.os === "osx" ? "Menlo" : "monospace"

    // ---------------------------------------------------------------- type scale (Material Design 3)
    // Whole font values without a family: Controls fill the family from the theme font, plain Text from the application font.
    // Use them as `font: Theme.typeBodyMedium`; QML does not allow `font:` together with `font.x:` on one item.
    readonly property font typeHeadlineMedium: Qt.font({ pixelSize: 28, weight: Font.Normal, letterSpacing: 0 })
    readonly property font typeHeadlineSmall: Qt.font({ pixelSize: 24, weight: Font.Normal, letterSpacing: 0 })
    readonly property font typeTitleLarge: Qt.font({ pixelSize: 22, weight: Font.Normal, letterSpacing: 0 })
    readonly property font typeTitleMedium: Qt.font({ pixelSize: 16, weight: Font.Medium, letterSpacing: 0.15 })
    readonly property font typeTitleSmall: Qt.font({ pixelSize: 14, weight: Font.Medium, letterSpacing: 0.1 })
    readonly property font typeBodyLarge: Qt.font({ pixelSize: 16, weight: Font.Normal, letterSpacing: 0.5 })
    readonly property font typeBodyMedium: Qt.font({ pixelSize: 14, weight: Font.Normal, letterSpacing: 0.25 })
    readonly property font typeBodySmall: Qt.font({ pixelSize: 12, weight: Font.Normal, letterSpacing: 0.4 })
    readonly property font typeLabelLarge: Qt.font({ pixelSize: 14, weight: Font.Medium, letterSpacing: 0.1 })
    readonly property font typeLabelMedium: Qt.font({ pixelSize: 12, weight: Font.Medium, letterSpacing: 0.5 })
    readonly property font typeLabelSmall: Qt.font({ pixelSize: 11, weight: Font.Medium, letterSpacing: 0.5 })
    readonly property font typeCode: Qt.font({ family: monoFamily, pixelSize: 14, weight: Font.Normal })
    readonly property font typeCodeSmall: Qt.font({ family: monoFamily, pixelSize: 12, weight: Font.Normal })
    readonly property int lineHeightHeadlineMedium: 36
    readonly property int lineHeightHeadlineSmall: 32
    readonly property int lineHeightTitleLarge: 28
    readonly property int lineHeightTitleMedium: 24
    readonly property int lineHeightTitleSmall: 20
    readonly property int lineHeightBodyLarge: 24
    readonly property int lineHeightBodyMedium: 20
    readonly property int lineHeightBodySmall: 16
    readonly property int lineHeightLabelLarge: 20
    readonly property int lineHeightLabelMedium: 16
    readonly property int lineHeightLabelSmall: 16
    readonly property int lineHeightCode: 20
    readonly property int lineHeightCodeSmall: 16

    // ---------------------------------------------------------------- shape
    readonly property int shapeExtraSmall: 4
    readonly property int shapeSmall: 8
    readonly property int shapeMedium: 12
    readonly property int shapeLarge: 16
    readonly property int shapeExtraLarge: 28

    // ---------------------------------------------------------------- spacing (4 dp grid)
    readonly property int spacingXs: 4
    readonly property int spacingS: 8
    readonly property int spacingM: 12
    readonly property int spacingL: 16
    readonly property int spacingXl: 24
    readonly property int spacingXxl: 32

    // ---------------------------------------------------------------- buttons
    // Rule: FilledButton for the one primary action of a view, TonalButton for secondary but emphasised actions,
    // TextButton for everything else and for all dialog actions. Icon-only actions are IconToolButtons.

    // ---------------------------------------------------------------- states
    readonly property real stateHover: 0.08
    readonly property real stateFocus: 0.10
    readonly property real statePressed: 0.10
    readonly property real stateDragged: 0.16
    readonly property real disabledContentOpacity: 0.38
    readonly property real disabledContainerOpacity: 0.12
    /** Disabled content (text, icons) and disabled container or outline, derived from the on-surface colour. */
    readonly property color disabledContent: Qt.alpha(textOnSurface, disabledContentOpacity)
    readonly property color disabledContainer: Qt.alpha(textOnSurface, disabledContainerOpacity)
    /** Keyboard focus ring: 3 px in the secondary colour, 2 px outside the shape. */
    readonly property int focusRingWidth: 3
    readonly property int focusRingOffset: 2

    // ---------------------------------------------------------------- motion
    readonly property int durationShort2: 100
    readonly property int durationShort3: 150
    readonly property int durationShort4: 200
    readonly property int durationMedium1: 250
    /** Delay of every tooltip. */
    readonly property int tooltipDelay: 500
    /** Maximum width of a plain tooltip. */
    readonly property int tooltipMaxWidth: 320
    /** Standard easing of Material Design 3 as a bezier curve for `easing.bezierCurve`. */
    readonly property var easingStandard: [0.2, 0.0, 0.0, 1.0, 1.0, 1.0]

    // ---------------------------------------------------------------- icon sizes
    /** Standard, inside buttons and chips, empty states. */
    readonly property int iconSize: 24
    readonly property int iconSizeSmall: 18
    readonly property int iconSizeLarge: 48

    // ---------------------------------------------------------------- icons (icons/Symbols.qrc)
    // Material Symbols, white glyphs that are tinted at run time (see components/Icon.qml).
    readonly property url iconFolder: "qrc:/symbols/folder.png"
    readonly property url iconFolderFilled: "qrc:/symbols/folder_fill.png"
    readonly property url iconOpenFolder: "qrc:/symbols/folder_open.png"
    readonly property url iconFiles: "qrc:/symbols/file_open.png"
    readonly property url iconNewProject: "qrc:/symbols/note_add.png"
    readonly property url iconAdd: "qrc:/symbols/add.png"
    readonly property url iconProject: "qrc:/symbols/description.png"
    readonly property url iconOnlineProject: "qrc:/symbols/folder_shared.png"
    readonly property url iconCloud: "qrc:/symbols/cloud.png"
    readonly property url iconCloudFilled: "qrc:/symbols/cloud_fill.png"
    readonly property url iconTwin: "qrc:/symbols/memory.png"
    readonly property url iconTwinFilled: "qrc:/symbols/memory_fill.png"
    readonly property url iconSettings: "qrc:/symbols/settings.png"
    readonly property url iconSave: "qrc:/symbols/save.png"
    readonly property url iconParse: "qrc:/symbols/fact_check.png"
    readonly property url iconCommit: "qrc:/symbols/commit.png"
    readonly property url iconUpload: "qrc:/symbols/cloud_upload.png"
    readonly property url iconDarkMode: "qrc:/symbols/dark_mode.png"
    readonly property url iconLightMode: "qrc:/symbols/light_mode.png"
    readonly property url iconSearch: "qrc:/symbols/search.png"
    readonly property url iconSplit: "qrc:/symbols/vertical_split.png"
    readonly property url iconClose: "qrc:/symbols/close.png"
    readonly property url iconTrash: "qrc:/symbols/delete.png"
    readonly property url iconMoveUp: "qrc:/symbols/arrow_upward.png"
    readonly property url iconMoveDown: "qrc:/symbols/arrow_downward.png"
    readonly property url iconExpand: "qrc:/symbols/expand_more.png"
    readonly property url iconCollapse: "qrc:/symbols/expand_less.png"
    readonly property url iconChevronDown: "qrc:/symbols/arrow_drop_down.png"
    readonly property url iconWarning: "qrc:/symbols/warning.png"
    readonly property url iconError: "qrc:/symbols/error.png"
    readonly property url iconInfo: "qrc:/symbols/info.png"
    readonly property url iconCheck: "qrc:/symbols/check_circle.png"
    readonly property url iconDone: "qrc:/symbols/check.png"
    readonly property url iconQuickstart: "qrc:/symbols/menu_book.png"
    readonly property url iconBack: "qrc:/symbols/arrow_back.png"
    readonly property url iconPanelClose: "qrc:/symbols/left_panel_close.png"
    readonly property url iconPanelOpen: "qrc:/symbols/left_panel_open.png"
    readonly property url iconCopy: "qrc:/symbols/content_copy.png"
    readonly property url iconBranch: "qrc:/symbols/fork_right.png"
    readonly property url iconHistory: "qrc:/symbols/history.png"
    readonly property url iconMore: "qrc:/symbols/more_vert.png"
    readonly property url iconConnection: "qrc:/symbols/dns.png"
    readonly property url iconRefresh: "qrc:/symbols/refresh.png"
    readonly property url iconEdit: "qrc:/symbols/edit.png"
    readonly property url iconPreview: "qrc:/symbols/visibility.png"
    // diagram editor
    readonly property url iconDiagram: "qrc:/symbols/schema.png"
    readonly property url iconEnlarge: "qrc:/symbols/open_in_full.png"
    readonly property url iconOpenWindow: "qrc:/symbols/open_in_new.png"
    readonly property url iconShowAsTab: "qrc:/symbols/tab.png"
    readonly property url iconFit: "qrc:/symbols/fit_screen.png"

    // ---------------------------------------------------------------- names used by the diagram editor
    // (from before the Material Design 3 roles; mapped onto them)
    readonly property color accent: primary
    readonly property color card: surfaceContainerLowest
    readonly property color panel: surfaceContainerLow
    readonly property color danger: error
    readonly property color textPrimary: textOnSurface
    readonly property color textSecondary: textOnSurfaceVariant

    /** Date of a commit as shown in the history, e.g. "18 Oct 2026, 14:03". Empty for unknown dates. */
    function formatCommitDate(date) {
        if (!date || isNaN(date.getTime()) || date.getFullYear() < 1980)
            return ""
        return Qt.formatDateTime(date, "d MMM yyyy, HH:mm")
    }

    function severityIcon(severity) {
        return severity >= 3 ? iconError : severity === 2 ? iconWarning : iconInfo
    }

    // ---------------------------------------------------------------- helpers
    readonly property var languages: ["Markdown", "YAML", "SysMLv2", "KerML"]

    function languageContainer(language) {
        switch (language) {
        case "Markdown": return successContainer
        case "YAML": return warningContainer
        case "SysMLv2": return infoContainer
        case "KerML": return purpleContainer
        default: return surfaceContainerHighest
        }
    }

    function languageOnContainer(language) {
        switch (language) {
        case "Markdown": return textOnSuccessContainer
        case "YAML": return textOnWarningContainer
        case "SysMLv2": return textOnInfoContainer
        case "KerML": return textOnPurpleContainer
        default: return textOnSurface
        }
    }

    function isCode(language) {
        return language === "SysMLv2" || language === "KerML"
    }

    function severityColor(severity) {
        return severity >= 3 ? error : severity === 2 ? warning : info
    }
}
