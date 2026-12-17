#ifndef AUDIO_H
#define AUDIO_H

#include <string>

void initAudio();
void playSound(const std::string& filepath);
void playMusic(const std::string& filepath);
void stopMusic();
void uninitAudio();

#endif // AUDIO_H
