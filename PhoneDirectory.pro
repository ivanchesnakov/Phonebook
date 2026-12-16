TEMPLATE = app
TARGET = PhoneDirectory

QT += core gui widgets sql
CONFIG += c++17
CONFIG -= app_bundle console

SOURCES += \
    main.cpp \
    models/Date.cpp \
    models/PhoneNumber.cpp \
    models/Contact.cpp \
    validators/ContactValidator.cpp \
    repositories/FileContactRepository.cpp \
    repositories/PostgresContactRepository.cpp \
    services/ContactService.cpp \
    gui/MainWindow.cpp \
    gui/ContactDialog.cpp

HEADERS += \
    models/Date.h \
    models/PhoneNumber.h \
    models/Contact.h \
    validators/ContactValidator.h \
    repositories/IContactRepository.h \
    repositories/FileContactRepository.h \
    repositories/PostgresContactRepository.h \
    services/ContactService.h \
    search/SearchCriteria.h \
    search/SortField.h \
    gui/MainWindow.h \
    gui/ContactDialog.h

# Qt SQL driver QPSQL must be installed in the selected Qt kit.
# On Windows, deploy the matching qsqlpsql plugin and PostgreSQL client DLLs.
