//
// Created by Moritz Herzog on 25.04.24.
//

#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QCoreApplication>
#include <QDebug>
#include <QUrl>
#include <mermaid/qt/SequenceDiagramItem.h>

#include "Models/SettingsMigration.h"

// Defined by CMake from the project version.
#ifndef STRUCTURA_VERSION_STRING
#define STRUCTURA_VERSION_STRING "0.0.0"
#endif

int main(int argc, char *argv[]) {
#ifdef Q_OS_LINUX
    // Native file and folder dialogs on Linux: the bundled Qt has neither the GTK nor the KDE platform theme, only the
    // xdg-desktop-portal one. Without a running portal it hands out no dialog and QtQuick.Dialogs falls back to its Qt
    // Quick dialog. "-platformtheme <name>" on the command line still wins; an environment value is overridden on
    // purpose, as the bundled Qt could not load other themes anyway. The previous value is restored below so that
    // programs started from the app (e.g. the browser) do not inherit it.
    const bool hadPlatformTheme = qEnvironmentVariableIsSet("QT_QPA_PLATFORMTHEME");
    const QByteArray previousPlatformTheme = qgetenv("QT_QPA_PLATFORMTHEME");
    qputenv("QT_QPA_PLATFORMTHEME", "xdgdesktopportal");
#endif
    QGuiApplication app(argc, argv);
#ifdef Q_OS_LINUX
    if (hadPlatformTheme)
        qputenv("QT_QPA_PLATFORMTHEME", previousPlatformTheme);
    else
        qunsetenv("QT_QPA_PLATFORMTHEME");
#endif

    // Roboto has to be registered before the Material style is loaded (it checks for the family when the module is
    // imported), so before the engine loads any QML. Roboto Mono is the code font.
    for (const char *file : {"Roboto-Regular.ttf", "Roboto-Medium.ttf", "Roboto-Bold.ttf", "Roboto-Italic.ttf",
                             "RobotoMono-Regular.ttf", "RobotoMono-Italic.ttf", "RobotoMono-Bold.ttf",
                             "RobotoMono-BoldItalic.ttf"}) {
        if (QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/") + QLatin1String(file)) == -1)
            qWarning() << "Could not load the bundled font" << file;
    }
    // Plain Text and TextEdit items use the application font, the Controls the theme font (also Roboto).
    QFont appFont = app.font();
    appFont.setFamily(QStringLiteral("Roboto"));
    app.setFont(appFont);

    QCoreApplication::setApplicationName("Structura Systems");
    QCoreApplication::setApplicationVersion(QStringLiteral(STRUCTURA_VERSION_STRING));
    QCoreApplication::setOrganizationName("Protestator-Research");
    QCoreApplication::setOrganizationDomain("https://protestator-research.com");
    // Lets Wayland compositors match the window to structurasystems.desktop.
    QGuiApplication::setDesktopFileName("structurasystems");

    // Takes over the settings of the former organization before the first QSettings is created.
    StructuraSystems::Client::migrateLegacyOrganizationSettings();

#ifndef Q_OS_MACOS
    // Initial icon; Main.qml switches between the dark and the light variant together with the theme.
    // Not on macOS: there the Dock icon is the one of the bundle.
    QGuiApplication::setWindowIcon(QIcon(QStringLiteral(":/appicon/app-icon-dark.png")));
#endif

    QQuickStyle::setStyle("Material");

    // "import StructuraSystems.Mermaid": the diagrams of the Mermaid cards.
    StructuraSystems::Mermaid::SequenceDiagramItem::registerQmlType();

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);
    QObject::connect(&engine, &QQmlApplicationEngine::quit,
                     &app, &QGuiApplication::quit);
    engine.loadFromModule("StructuraSystems", "Main");

    return app.exec();
}
