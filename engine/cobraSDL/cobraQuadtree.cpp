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

#include "cobraQuadtree.h"
#include "cobraMath.h"
#include "errorlog.h"
#include <iostream>

CobraQuadtree::CobraQuadtree(Recti worldBounds)
{
    dLog("Init CobraQuadtree with rect: %d %d %d %d", worldBounds.x, worldBounds.y, worldBounds.w, worldBounds.h);
    root = new Node(0, worldBounds);
}

CobraQuadtree::~CobraQuadtree() {
    clear();
    delete root; // Root is cleaned by the Node destructor's recursive call
}

// Clears all objects from the tree (used at the start of a frame update)
void CobraQuadtree::clear() {
    clear(root);
}

void CobraQuadtree::clear(Node* node) {
    node->objects.clear();
    for (int i = 0; i < 4; ++i) {
        if (node->children[i]) {
            clear(node->children[i]);
            delete node->children[i];
            node->children[i] = nullptr;
        }
    }
}

// Splits a node into four children nodes
void CobraQuadtree::split(Node* node) {
    int subWidth = node->bounds.w / 2;
    int subHeight = node->bounds.h / 2;
    int x = node->bounds.x;
    int y = node->bounds.y;
    int level = node->level + 1;
    int subWidth2 = node->bounds.w - subWidth;
    int subHeight2 = node->bounds.h - subHeight;

    node->children[0] = new Node(level, {x + subWidth, y, subWidth2, subHeight});        // Top-Right
    node->children[1] = new Node(level, {x, y, subWidth, subHeight});                    // Top-Left
    node->children[2] = new Node(level, {x, y + subHeight, subWidth, subHeight2});       // Bottom-Left
    node->children[3] = new Node(level, {x + subWidth, y + subHeight, subWidth2, subHeight2}); // Bottom-Right

}

// Determines which child node an object belongs to (-1 if it spans multiple nodes or stays in the parent)
int CobraQuadtree::getIndex(Node* node, cobraRenderObject* obj) {
    int index = -1;
    double verticalMidpoint = node->bounds.x + (node->bounds.w / 2);
    double horizontalMidpoint = node->bounds.y + (node->bounds.h / 2);

    bool topQuadrant = (obj->getY() < horizontalMidpoint && obj->getY() + obj->getHeight() < horizontalMidpoint);
    bool bottomQuadrant = (obj->getY() > horizontalMidpoint);

    if (obj->getX() < verticalMidpoint && obj->getX() + obj->getWidth() < verticalMidpoint) { // Left side
        if (topQuadrant) index = 1;
        else if (bottomQuadrant) index = 2;
    } else if (obj->getX() > verticalMidpoint) { // Right side
        if (topQuadrant) index = 0;
        else if (bottomQuadrant) index = 3;
    }
    // If index is -1, the object spans boundary lines and stays in the current node.

    return index;
}

// Public insert function
void CobraQuadtree::insert(cobraRenderObject* obj) {
    insert(root, obj);
}

// Internal recursive insert function
void CobraQuadtree::insert(Node* node, cobraRenderObject* obj) {
    if (node->children[0]) { // If the node has been split
        int index = getIndex(node, obj);

        if (index != -1) {
            insert(node->children[index], obj); // Insert into the child
            return;
        }
    }

    node->objects.push_back(obj); // Object stays in this node

    // If we exceed capacity and haven't reached max depth, split the node and redistribute
    if (node->objects.size() > MAX_OBJECTS_PER_NODE && node->level < MAX_QUADTREE_LEVELS) {
        if (!node->children[0]) {
            split(node);
        }

        // Re-distribute existing objects to new children
        int i = 0;
        while (i < node->objects.size()) {
            int index = getIndex(node, node->objects[i]);
            if (index != -1) {
                insert(node->children[index], node->objects[i]);
                node->objects.erase(node->objects.begin() + i); // Remove from parent
            } else {
                i++; // Keep it in the parent node if it spans boundaries
            }
        }
    }
}

// Public retrieve function
std::vector<cobraRenderObject*> CobraQuadtree::retrieve(Recti area) {
    std::vector<cobraRenderObject*> foundObjects;
    retrieve(root, foundObjects, area);
    return foundObjects;
}

// Internal recursive retrieve function
void CobraQuadtree::retrieve(Node* node, std::vector<cobraRenderObject*>& returnObjects, Recti area)
{

    // Simple AABB intersection check for retrieve
    if (checkAABBIntersection(node->bounds, area)) {
        // Add objects stored directly in this node
        returnObjects.insert(returnObjects.end(), node->objects.begin(), node->objects.end());

        // If split, check children recursively
        if (node->children[0]) {
            for (int i = 0; i < 4; ++i) {
                retrieve(node->children[i], returnObjects, area);
            }
        }
    }
}
