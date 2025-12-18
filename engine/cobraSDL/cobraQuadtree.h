// !!!!!!!!!!!! need more testing does not work correctly !!!!!!!!!!!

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
#ifndef COBRAQUADTREE_H
#define COBRAQUADTREE_H

#include <vector>
#include "cobraglobals.h"
#include "cobraRenderObject.h" // Assuming this defines your render objects

// Constants
const int MAX_OBJECTS_PER_NODE = 10;
const int MAX_QUADTREE_LEVELS = 5;

class CobraQuadtree {
private:
    // Inner structure representing one node/quadrant in the tree
    struct Node {
        int level;
        RectI bounds;
        std::vector<cobraRenderObject*> objects;
        Node* children[4]; // 0: Top-Right, 1: Top-Left, 2: Bottom-Left, 3: Bottom-Right

        Node(int pLevel, RectI pBounds) : level(pLevel), bounds(pBounds) {
            for (int i = 0; i < 4; ++i) children[i] = nullptr;
        }

        ~Node() {
            for (int i = 0; i < 4; ++i) {
                if (children[i]) delete children[i];
            }
        }
    };

    Node* root;

    // Helper functions for internal logic
    void clear(Node* node);
    void split(Node* node);
    int getIndex(Node* node, cobraRenderObject* obj);
    void insert(Node* node, cobraRenderObject* obj);
    void retrieve(Node* node, std::vector<cobraRenderObject*>& returnObjects, RectI area);

public:
    CobraQuadtree(RectI worldBounds);
    ~CobraQuadtree();

    // Public API
    void clear();
    void insert(cobraRenderObject* obj);
    std::vector<cobraRenderObject*> retrieve(RectI area);
};

#endif // COBRAQUADTREE_H
