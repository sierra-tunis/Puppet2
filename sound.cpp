//see: https://stackoverflow.com/questions/22253074/how-to-play-or-open-mp3-or-wav-sound-file-in-c-program


#include "sound.hpp"
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#include <iostream>
#include <vector>

//#define PATH_TO_AUDIO "C:\\Users\\Sierra\\source\\repos\\Puppet2\\Puppet2\\assets\\audio\\"

std::string Sound::default_path = Sound::debug_path;

ma_engine Sound::mini_audio;

bool Sound::initialize() {
	if(ma_engine_init(NULL,&mini_audio) != MA_SUCCESS){
		std::cout<< "Failed to initialize mini_audio\n";
		return false;
	}
	return true;
}

bool Sound::load(){
	sound_ = new ma_sound();
	if(ma_sound_init_from_file(&mini_audio,std::string(std::string(path_) + std::string(fname_)).c_str(),0,NULL,NULL,sound_) != MA_SUCCESS){
		std::cout << "Failed to initialize sound!";
		return false;
	}
	is_loaded_ = true;
	return true;
}

bool Sound::unload() {
	ma_sound_uninit(sound_);
	delete sound_;
	sound_ = nullptr;
	is_loaded_ = false;
	return true;

}

bool Sound::play() {
	if (is_loaded_) {
	
		ma_sound_set_looping(sound_,false);	
		ma_sound_start(sound_);

		is_playing_ = true;
		return true;
	}
	else return false;
}

bool Sound::playOnLoop() {

	if (is_loaded_ && !is_playing_) {
		ma_sound_set_looping(sound_,true);
		ma_sound_start(sound_);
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
		ma_sound_stop(sound_);
		ma_sound_seek_to_pcm_frame(sound_,0);
		is_playing_ = false;
		return true;
	}
	else return false;
}

bool Sound::setGain(float gain, bool int32) {
	ma_sound_set_volume(sound_,gain);
	gain_ = gain;
	return true;
}

bool Sound::setGain_int16(float gain) {
	return setGain(gain,false);
}

bool Sound::setGain_int32(float gain) {
	return setGain(gain,true);
}
