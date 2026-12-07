#include "Application.h"
#include "settings/FileSettings.h"
#include <QTranslator>
#include <QLibraryInfo>

Application::Application(int& argc, char* argv[]) : QApplication(argc, argv) {
    setOrganizationName(Name);
    setApplicationName(Name);
    setApplicationVersion(Version);

#ifdef Q_OS_WIN
    QSettings::setDefaultFormat(QSettings::IniFormat);
#endif

    FileSettings settings;
    QLocale::setDefault(QLocale(settings.applicationLanguage().isEmpty() ? QLocale::system() : QLocale(settings.applicationLanguage())));

    installTranslators();
}

void Application::installTranslators() {
    auto qtTranslator = new QTranslator(this);

    if (qtTranslator->load(QLocale(), "qt", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        installTranslator(qtTranslator);
    }

    auto qtbaseTranslator = new QTranslator(this);

    if (qtbaseTranslator->load(QLocale(), "qtbase", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        installTranslator(qtbaseTranslator);
    }

    auto appTranslator = new QTranslator(this);

    if (appTranslator->load(QLocale(), PROJECT_NAME, "_", ":/i18n")) {
        installTranslator(appTranslator);
    }
}
