#pragma once

#ifndef PUPPET_SOUND
#define PUPPET_SOUND
#include<string>
#define NOMINMAX
#include<miniaudio.h>

#include "DebugPath.hpp"

class Sound {
	bool looping_;

	std::string fname_;
	std::string path_;
	std::string name_;

	bool is_loaded_;
	bool is_playing_;

	float gain_;

	ma_sound* sound_;

	static ma_engine mini_audio;

	bool setGain_int16(float gain);

	bool setGain_int32(float gain);

public:

	static constexpr char debug_path[] = DEBUG_PATH;
	static std::string default_path;

	static bool initialize();

	Sound() :name_(""), fname_("default_constructor_noise.wav"),path_(""),sound_(nullptr),is_loaded_(false),is_playing_(false) {};

	Sound(std::string name, std::string fname, std::string path=default_path) :
		name_(name),
		path_(path),
		fname_(fname),
		is_loaded_(false),
		is_playing_(false),
		sound_(nullptr){}

	bool play();

	bool play(float gain,bool int32=false);

	bool playOnLoop();

	bool playOnLoop(float gain,bool int32=false);

	bool stop();

	bool load();

	bool unload();

	bool setGain(float gain, bool int32=false);

	bool isPlaying() {
		return is_playing_;
	}
};

#endif
