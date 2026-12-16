
TEMPLATE = app
TARGET = PhoneDirectory

CONFIG += console c++17
CONFIG -= app_bundle

SOURCES += \
    main.cpp \
    models/Date.cpp \
    models/PhoneNumber.cpp \
    models/Contact.cpp \
    validators/ContactValidator.cpp \
    repositories/FileContactRepository.cpp \
    services/ContactService.cpp \
    console/ConsoleInterface.cpp

HEADERS += \
    models/Date.h \
    models/PhoneNumber.h \
    models/Contact.h \
    validators/ContactValidator.h \
    repositories/IContactRepository.h \
    repositories/FileContactRepository.h \
    services/ContactService.h \
    search/SearchCriteria.h \
    search/SortField.h \
    console/ConsoleInterface.h

DESTDIR = .

