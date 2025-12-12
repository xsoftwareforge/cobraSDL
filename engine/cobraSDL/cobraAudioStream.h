//-----------------------------------------------------------------------------
// Cobra Game Game Engine
// Copyright (C) huehn-Software
//
// @Author  T.Huehn (XXTH)
// @Desc    AudioStream SDL / wav
// @created 2024-12-06
//-----------------------------------------------------------------------------
#ifndef _COBRAAUDIOSTREAM_H_
#define _COBRAAUDIOSTREAM_H_

#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif

#include "cobraBaseObject.h"
#include "errorlog.h"

class cobraAudioStream : public CobraBaseObject
{
private:
    const char* mFileName;
    bool mInitDone;
    bool mPlaying;
    bool mLooping;
    SDL_AudioStream *mStream ;
    Uint8 *mWavData;
    Uint32 mWaveDataLen = 0;
    SDL_AudioDeviceID mAudioDevice;
    float mGain; //volume 0.f..1.f

public:
    cobraAudioStream( const char* lFilename)
     : mInitDone(false)
     , mPlaying(false)
     , mLooping(false)
     , mStream(NULL)
     , mWavData(NULL)
     , mWaveDataLen(0)
     , mGain(1.f)
    {
        setVisible(false); //sound does not need draw

#ifdef COBRA_SDL3
        mAudioDevice =  SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
#else
        mAudioDevice = 0;
        Log("Did not implement Audio in SDL2 ....FIXME ?! ");
#endif
        if (mAudioDevice != 0) {
            Log("Open audio device: %d", mAudioDevice);
            mInitDone = loadWAV(lFilename);
        }
        else
            Log("Failed to open audio device!");

    }
    ~cobraAudioStream(){
        SDL_free(mWavData);
    }


    bool loadWAV(const char * lFilename);
    bool play();
    bool stop();
    bool resume();
    void Update(Uint32 dt) override;
    bool isPlaying() {return mPlaying;}
    void setLooping(bool value) {mLooping = value;}
    bool setGain(float value);
    float getGain() { return mGain; }

}; //class

#endif //_COBRAAUDIOSTREAM_H_
