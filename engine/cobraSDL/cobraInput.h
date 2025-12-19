//-----------------------------------------------------------------------------
// Copyright (c) 2025 Ohmtal Game Studio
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
#pragma once
#ifdef COBRA_SDL3
#include <SDL3/SDL.h>
#else
#include <SDL2/SDL.h>
#endif

#include <unordered_map>
#include <vector>  // <--- Add this include
#include <string>

// 1. Define your Input Types
enum class CobraInputType { KEYBOARD, MOUSE };

struct CobraBinding {
    CobraInputType type;
    int code; // This will hold either SDL_Scancode or SDL_MouseButton
};

class CobraInput {
private:
    std::unordered_map<std::string, std::vector<CobraBinding>> mBindings;

public:
    //----------------------------------------------------------------------
    // Bind Keyboard
    void bindKey(const std::string& action, SDL_Scancode code)
    {
        mBindings[action].push_back({CobraInputType::KEYBOARD, (int)code});
    }
    //----------------------------------------------------------------------
    // Bind Mouse (e.g., SDL_BUTTON_LEFT)
    void bindMouse(const std::string& action, int button)
    {
        mBindings[action].push_back({CobraInputType::MOUSE, button});
    }
    //----------------------------------------------------------------------
    bool isActionActive(const std::string& action)
    {
        // SDL_PumpEvents();

        // Get Keyboard State
        int numkeys;
        const bool* kState = SDL_GetKeyboardState(&numkeys);

        // Get Mouse State
        float msX, msY;
        Uint32 mState = SDL_GetMouseState(&msX, &msY);

        auto it = mBindings.find(action);
        if (it == mBindings.end()) return false;

        for (const auto& b : it->second) {
            if (b.type == CobraInputType::KEYBOARD) {
                if (b.code >= 0 && b.code < numkeys && kState[b.code]) return true;
            }
            else if (b.type == CobraInputType::MOUSE) {
                // Use the SDL_BUTTON_MASK macro to check the specific bit
                if (mState & SDL_BUTTON_MASK(b.code)) return true;
            }
        }
        return false;
    }
    //----------------------------------------------------------------------
}; //Class
