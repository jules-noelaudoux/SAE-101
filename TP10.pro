TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
    affichage.cpp \
    audio.cpp \
    jeu.cpp \
    labyrinthe.cpp \
    main.cpp \
    scores.cpp

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

HEADERS += \
    affichage.h \
    audio.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    scores.h \
    type.h \
    miniaudio.h

RESOURCES += \
    resources.qrc

# 1. Bibliothèques système requises par miniaudio sous Linux (IUT)
LIBS += -lpthread -lm -ldl

# 2. Copie automatique du dossier assets dans le dossier de compilation
assets.files = $$PWD/assets
assets.path = $$OUT_PWD
COPIES += assets
