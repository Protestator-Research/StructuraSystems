//
// Created by Moritz Herzog on 25.04.24.
//

#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QCoreApplication>
#include <QUrl>

#include "Models/SettingsMigration.h"

// Defined by CMake from the project version.
#ifndef STRUCTURA_VERSION_STRING
#define STRUCTURA_VERSION_STRING "0.0.0"
#endif

int main(int argc, char *argv[]) {
    // Must be set before the application object exists, otherwise Qt Quick Controls ignores it.
    if (!qEnvironmentVariableIsSet("QT_QUICK_CONTROLS_MATERIAL_VARIANT"))
        qputenv("QT_QUICK_CONTROLS_MATERIAL_VARIANT", "Dense");

    QGuiApplication app(argc, argv);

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

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);
    QObject::connect(&engine, &QQmlApplicationEngine::quit,
                     &app, &QGuiApplication::quit);
    engine.loadFromModule("StructuraSystems", "Main");

    return app.exec();
}
