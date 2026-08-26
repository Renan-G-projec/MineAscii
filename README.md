<!-- Ad Maiorem Dei Gloriam!-->
# MineAscii

A simple voxel engine written in C with OpenGL that renders directly in your terminal.

## Description
This project is a block-based game implementation in C. The project uses OpenGL and offscreen rendering, taking the pixels from the GPU and building an optimized buffer. Tree shaking (aka buffer diffing) is yet not fully supported, but the game already groups by colors and write to the terminal in only one single syscall per frame.

## Features
- OpenGL Rendering
- Termios Unix API
- Optimized screen rendering
- TrueColors (24-bit colors escape codes)

## Tecnologies
- C
- OpenGL
- Ansi escape Codes

## Future Plans
- The project still don't have a version for windows. Though, the defined macros make more easy to port between Operating Systems.
- Input is still weird by terminal emulation variations. Another library is needed to take user input.
- Clock is still not implemented. Nor deltatime. So the game speed shall be inconsistent by now.