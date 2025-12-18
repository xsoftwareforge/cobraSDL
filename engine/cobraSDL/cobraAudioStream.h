//-----------------------------------------------------------------------------
// Copyright (c) 2024 Ohmtal Game Studio
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
// IN THE SOFTWARE.
//-----------------------------------------------------------------------------
// Cobra Game Engine
//
// @Author  T.Huehn (XXTH)
// @Desc    AudioStream SDL / wav
// @created 2024-12-06
//-----------------------------------------------------------------------------
#pragma once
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
#ifndef COBRA_SDL3
    SDL_AudioSpec mSpec;
    Uint8 *mMixBuffer;
    Uint32 mMixBufferLen = 0;
    bool mConvertedBuffer;
#endif

public:
    cobraAudioStream( const char* lFilename)
     : mInitDone(false)
     , mPlaying(false)
     , mLooping(false)
     , mStream(nullptr)
     , mWavData(nullptr)
     , mWaveDataLen(0)
     , mGain(1.f)
#ifndef COBRA_SDL3
     , mMixBuffer(nullptr)
     , mMixBufferLen(0)
     , mConvertedBuffer(false)
#endif
    {
        setVisible(false); //sound does not need draw

#ifdef COBRA_SDL3
        mAudioDevice =  SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (mAudioDevice != 0) {
            dLog("Open audio device: %d", mAudioDevice);
            mInitDone = loadWAV(lFilename);
        }
        else
            Log("Failed to open audio device!");
#else
        mAudioDevice = 0;
        mInitDone = loadWAV(lFilename);
#endif

    }
    ~cobraAudioStream(){
    #ifdef COBRA_SDL3
        if (mStream) {
            SDL_DestroyAudioStream(mStream);
            mStream = nullptr;
        }
    #endif
        if (mAudioDevice != 0) {
            SDL_CloseAudioDevice(mAudioDevice);
            mAudioDevice = 0;
        }
#ifndef COBRA_SDL3
        if (mMixBuffer) {
            SDL_free(mMixBuffer);
            mMixBuffer = nullptr;
            mMixBufferLen = 0;
        }
#endif
        if (mWavData) {
        #ifdef COBRA_SDL3
            SDL_free(mWavData);
        #else
            if (mConvertedBuffer)
                SDL_free(mWavData);
            else
                SDL_FreeWAV(mWavData);
        #endif
            mWavData = nullptr;
        }
    }


    bool loadWAV(const char * lFilename);
    bool play();
    bool stop();
    bool resume();
    void Update(const double& dt) override;
    bool isPlaying() {return mPlaying;}
    void setLooping(bool value) {mLooping = value;}
    bool setGain(float value);
    float getGain() { return mGain; }

}; //class

#endif //_COBRAAUDIOSTREAM_H_
