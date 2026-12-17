#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "audio.h"
#include <iostream>

static ma_engine engine;
static bool isInitialized = false;

static ma_sound music;
static bool isMusicLoaded = false;

void initAudio() {
    if (ma_engine_init(NULL, &engine) == MA_SUCCESS) {
        isInitialized = true;
    } else {
        std::cerr << "Echec de l'initialisation du moteur audio." << std::endl;
    }
}

void playSound(const std::string& filepath) {
    if (isInitialized) {
        ma_engine_play_sound(&engine, filepath.c_str(), NULL);
    }
}

void playMusic(const std::string& filepath) {
    if (!isInitialized) return;

    stopMusic(); // Stop and unload any previous music

    if (ma_sound_init_from_file(&engine, filepath.c_str(), MA_SOUND_FLAG_STREAM, NULL, NULL, &music) == MA_SUCCESS) {
        ma_sound_set_looping(&music, MA_TRUE);
        ma_sound_start(&music);
        isMusicLoaded = true;
    } else {
        std::cerr << "Impossible de charger la musique : " << filepath << std::endl;
    }
}

void stopMusic() {
    if (isMusicLoaded) {
        ma_sound_stop(&music);
        ma_sound_uninit(&music);
        isMusicLoaded = false;
    }
}

void uninitAudio() {
    if (isInitialized) {
        stopMusic();
        ma_engine_uninit(&engine);
        isInitialized = false;
    }
}