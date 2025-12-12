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
#include "cobraAudioStream.h"
#include "errorlog.h"


#ifdef COBRA_SDL3 //FIXME
void cobraAudioStream::Update(Uint32 dt)
{
    if (mInitDone && mPlaying && mLooping)
    {
        /* see if we need to feed the audio stream more data yet.
         *       We're being lazy here, but if there's less than the entire wav file left to play,
         *       just shove a whole copy of it into the queue, so we always have _tons_ of
         *       data queued for playback. */
        if (SDL_GetAudioStreamAvailable(mStream) < (int)mWaveDataLen) {
            // feed more data to the stream. It will queue at the end, and trickle out as the hardware needs more data.
            SDL_PutAudioStreamData(mStream, mWavData, mWaveDataLen);
        }
    }
}


bool cobraAudioStream::loadWAV(const char * lFilename)
{
    if (mAudioDevice == 0)
        return false;

    if (mWavData)
        SDL_free(mWavData);

    mFileName = lFilename;

    SDL_AudioSpec spec;
    /* Load the .wav file from wherever the app is being run from. */
    if (!SDL_LoadWAV(lFilename, &spec, &mWavData, &mWaveDataLen)) {
        Log("Couldn't load .wav file: %s", SDL_GetError());
        return false;
    }

    mStream = SDL_CreateAudioStream(&spec, NULL);
    if (!mStream) {
        Log("Couldn't create audio stream: %s", SDL_GetError());
        return false;
    }

    if (!SDL_BindAudioStream(mAudioDevice, mStream)) {
        Log("Failed to bind '%s' stream to device: %s", lFilename, SDL_GetError());
        return false;
    }

    return true;
}


bool cobraAudioStream::play()
{
    if (!mInitDone)
        return false;
    mPlaying=true;
    /* SDL_OpenAudioDeviceStream starts the device paused. You have to tell it to start! */
//    SDL_ResumeAudioStreamDevice(mStream);
    if (!SDL_PutAudioStreamData(mStream, mWavData, (int) mWaveDataLen)) {
        Log("Failed to put '%s' data into stream: %s", mFileName, SDL_GetError());
        return false;
    }
    /* tell SDL we won't be sending more data to this stream, so don't hold back for resampling. */
    SDL_FlushAudioStream(mStream);

    return true;
}

bool cobraAudioStream::stop()
{
    if (!mInitDone)
        return false;

    mPlaying = false;
    return SDL_PauseAudioStreamDevice(mStream);
}


bool cobraAudioStream::resume()
{
    if (!mInitDone || mPlaying)
        return false;

    mPlaying=true;
    return SDL_ResumeAudioStreamDevice(mStream);
}


bool cobraAudioStream::setGain(float value)
{
    if ( !mInitDone )
        return false;
    if (value > 1.f)
        value = 1.f;
    else if (value < 0.f )
        value = 0.f;

    return SDL_SetAudioStreamGain(mStream, value);
}
#else //SDL2=>

    void cobraAudioStream::Update(Uint32 dt) {}
    bool cobraAudioStream::loadWAV(const char * lFilename) {return false;}
    bool cobraAudioStream::play() {return false;}
    bool cobraAudioStream::stop() {return false;}
    bool cobraAudioStream::resume() {return false;}
    bool cobraAudioStream::setGain(float value) {return false;}

#endif //SDL3
