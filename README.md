# Image Gallery Simulation

An interactive image gallery application demonstrating **Doubly Linked List** data structure with visual **FORWARD** and **BACKWARD** navigation buttons.

## Overview

This project implements a complete image gallery where you can navigate through images using bidirectional controls, showcasing the power of doubly linked lists for sequential navigation.

**Key Features:**
- Navigate with NEXT (►) and PREVIOUS (◄) buttons
- Jump to first/last image instantly
- Add/remove images dynamically
- View gallery statistics
- 8 pre-loaded sample images

**Quick Start:**
```bash
make
./image_gallery
```

## Getting Started

### Prerequisites
- C++ compiler with C++11 support (g++, clang++)
- Make utility
- Linux/Unix environment

### Navigation Controls
Once in the gallery:
- **N** - Next image (move forward)
- **P** - Previous image (move backward)
- **F** - Jump to first image
- **L** - Jump to last image
- **G** - Go to specific position
- **A** - Show all images
- **I** - Display image details
## 🌟 Key Concepts

### Doubly Linked List Structure
```
Node: [ prev | data | next ]
        ↓             ↓
    Previous      Next Node
       Node

List: HEAD → [Node1] ⇄ [Node2] ⇄ [Node3] ← TAIL
```

### Advantages
- O(1) forward/backward navigation
- O(1) insertion/deletion at current position
## 💡 Use Cases

- Learning data structures visually
- Understanding bidirectional navigation
- Photo gallery management concepts
- Demonstrating linked list operations
- Interview preparation
- Academic projects
- Portfolio demonstrations

