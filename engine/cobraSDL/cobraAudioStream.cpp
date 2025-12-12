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

#ifndef COBRA_SDL3
#include <string.h>
#endif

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

    mInitDone = false;

    if (mStream) {
        SDL_DestroyAudioStream(mStream);
        mStream = NULL;
    }

    if (mWavData) {
        SDL_free(mWavData);
        mWavData = NULL;
        mWaveDataLen = 0;
    }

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
        SDL_DestroyAudioStream(mStream);
        mStream = NULL;
        return false;
    }

    mInitDone = true;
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

void cobraAudioStream::Update(Uint32 dt)
{
    if (mInitDone && mPlaying && mLooping)
    {
        if (SDL_GetQueuedAudioSize(mAudioDevice) < mWaveDataLen) {
            const Uint8 *src = mWavData;
            Uint32 len = mWaveDataLen;
            if (mGain != 1.f) {
                int volume = (int)(mGain * SDL_MIX_MAXVOLUME);
                if (!mMixBuffer || mMixBufferLen < mWaveDataLen) {
                    if (mMixBuffer)
                        SDL_free(mMixBuffer);
                    mMixBuffer = (Uint8 *)SDL_malloc(mWaveDataLen);
                    mMixBufferLen = mWaveDataLen;
                }
                if (mMixBuffer) {
                    SDL_memset(mMixBuffer, 0, mWaveDataLen);
                    SDL_MixAudioFormat(mMixBuffer, mWavData, mSpec.format, mWaveDataLen, volume);
                    src = mMixBuffer;
                }
            }

            SDL_QueueAudio(mAudioDevice, src, len);
        }
    }
}

bool cobraAudioStream::loadWAV(const char * lFilename)
{
    mInitDone = false;

    if (mAudioDevice != 0) {
        SDL_CloseAudioDevice(mAudioDevice);
        mAudioDevice = 0;
    }

    if (mWavData) {
        if (mConvertedBuffer)
            SDL_free(mWavData);
        else
            SDL_FreeWAV(mWavData);
        mWavData = NULL;
        mWaveDataLen = 0;
        mConvertedBuffer = false;
    }

    if (mMixBuffer) {
        SDL_free(mMixBuffer);
        mMixBuffer = NULL;
        mMixBufferLen = 0;
    }

    SDL_AudioSpec spec;
    Uint8* wavData = NULL;
    Uint32 wavLen = 0;

    if (!SDL_LoadWAV(lFilename, &spec, &wavData, &wavLen)) {
        Log("Couldn't load .wav file: %s", SDL_GetError());
        return false;
    }

    SDL_AudioSpec obtained;
    SDL_zero(obtained);

    mAudioDevice = SDL_OpenAudioDevice(NULL, 0, &spec, &obtained, SDL_AUDIO_ALLOW_ANY_CHANGE);
    if (mAudioDevice == 0) {
        Log("Failed to open audio device for '%s': %s", lFilename, SDL_GetError());
        SDL_FreeWAV(wavData);
        return false;
    }

    // Convert to device format if needed
    SDL_AudioCVT cvt;
    if (SDL_BuildAudioCVT(&cvt, spec.format, spec.channels, spec.freq,
                          obtained.format, obtained.channels, obtained.freq) < 0) {
        Log("Failed to build audio converter for '%s': %s", lFilename, SDL_GetError());
        SDL_FreeWAV(wavData);
        SDL_CloseAudioDevice(mAudioDevice);
        mAudioDevice = 0;
        return false;
    }

    Uint8* targetBuf = wavData;
    Uint32 targetLen = wavLen;

    if (cvt.needed) {
        targetLen = wavLen * cvt.len_mult;
        targetBuf = (Uint8*)SDL_malloc(targetLen);
        if (!targetBuf) {
            Log("Failed to alloc conversion buffer for '%s'", lFilename);
            SDL_FreeWAV(wavData);
            SDL_CloseAudioDevice(mAudioDevice);
            mAudioDevice = 0;
            return false;
        }
        SDL_memcpy(targetBuf, wavData, wavLen);
        cvt.buf = targetBuf;
        cvt.len = wavLen;

        if (SDL_ConvertAudio(&cvt) < 0) {
            Log("Failed to convert audio for '%s': %s", lFilename, SDL_GetError());
            SDL_free(targetBuf);
            SDL_FreeWAV(wavData);
            SDL_CloseAudioDevice(mAudioDevice);
            mAudioDevice = 0;
            return false;
        }
        targetLen = cvt.len_cvt;
        SDL_FreeWAV(wavData);
    }

    mFileName = lFilename;
    mSpec = obtained;
    mWavData = targetBuf;
    mWaveDataLen = targetLen;
    mConvertedBuffer = cvt.needed;

    mInitDone = true;
    return true;
}

bool cobraAudioStream::play()
{
    if (!mInitDone)
        return false;

    mPlaying = true;

    const Uint8 *src = mWavData;
    Uint32 len = mWaveDataLen;

    if (mGain != 1.f) {
        int volume = (int)(mGain * SDL_MIX_MAXVOLUME);
        if (!mMixBuffer || mMixBufferLen < mWaveDataLen) {
            if (mMixBuffer)
                SDL_free(mMixBuffer);
            mMixBuffer = (Uint8 *)SDL_malloc(mWaveDataLen);
            mMixBufferLen = mWaveDataLen;
        }
        if (mMixBuffer) {
            SDL_memset(mMixBuffer, 0, mWaveDataLen);
            SDL_MixAudioFormat(mMixBuffer, mWavData, mSpec.format, mWaveDataLen, volume);
            src = mMixBuffer;
        }
    }

    SDL_ClearQueuedAudio(mAudioDevice);
    if (SDL_QueueAudio(mAudioDevice, src, len) != 0) {
        Log("Failed to queue '%s': %s", mFileName, SDL_GetError());
        mPlaying = false;
        return false;
    }
    SDL_PauseAudioDevice(mAudioDevice, 0);
    return true;
}

bool cobraAudioStream::stop()
{
    if (!mInitDone)
        return false;

    mPlaying = false;
    SDL_ClearQueuedAudio(mAudioDevice);
    SDL_PauseAudioDevice(mAudioDevice, 1);
    return true;
}

bool cobraAudioStream::resume()
{
    if (!mInitDone || mPlaying)
        return false;

    Uint32 queued = SDL_GetQueuedAudioSize(mAudioDevice);
    if (queued == 0) {
        // No data buffered anymore, start from beginning.
        return play();
    }

    SDL_PauseAudioDevice(mAudioDevice, 0);
    mPlaying = true;
    return true;
}

bool cobraAudioStream::setGain(float value)
{
    if (value > 1.f)
        value = 1.f;
    else if (value < 0.f)
        value = 0.f;

    mGain = value;
    return true;
}

#endif //SDL3
