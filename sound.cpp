//see: https://stackoverflow.com/questions/22253074/how-to-play-or-open-mp3-or-wav-sound-file-in-c-program


#include "sound.hpp"
//#include <miniaudio.h>
#include <iostream>
#include <vector>

//#define PATH_TO_AUDIO "C:\\Users\\Sierra\\source\\repos\\Puppet2\\Puppet2\\assets\\audio\\"

std::string Sound::default_path = Sound::debug_path;

ma_engine* Sound::pXAudio2;

void Sound::initialize() {
	
}

bool Sound::load(){
	is_loaded_ = true;
	return true;
}

bool Sound::unload() {
	return false;

}

bool Sound::play() {
	if (is_loaded_) {
		is_playing_ = true;
		return true;
	}
	else return false;
}

bool Sound::playOnLoop() {

	if (is_loaded_ && !is_playing_) {
		is_playing_ = true;
		return true;
	}
	else {
		return false;
	}
}

bool Sound::play(float gain,bool int32) {
	is_playing_ = false;
	return setGain(gain,int32) && play();
}

bool Sound::playOnLoop(float gain,bool int32) {
	return !isPlaying() && setGain(gain,int32) && playOnLoop();
}

bool Sound::stop() {
	if (is_loaded_ && is_playing_) {
		is_playing_ = false;
		return true;
	}
	else return false;
}

bool Sound::setGain(float gain, bool int32) {
	if (int32) {
		return setGain_int32(gain);
	} else {
		return setGain_int16(gain);
	}
}

bool Sound::setGain_int16(float gain) {
	if (is_playing_ || !is_loaded_) {
		return false;
	} else {
		gain_ = gain;
		return true;
	}
}

bool Sound::setGain_int32(float gain) {
	if (is_playing_ || !is_loaded_) {
		return false;
	}
	else {
		gain_ = gain;
		return true;
	}
}
