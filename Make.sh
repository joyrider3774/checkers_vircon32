#!/bin/bash
# Build script for Checkers for Vircon32.
# Assumes compile, assemble, png2vircon, wav2vircon and packrom are on PATH.

abort_build()
{
    echo
    echo BUILD FAILED
    exit 1
}

# create obj and bin folders if non existing, since the
# development tools will not create them themselves
mkdir -p obj
mkdir -p bin

echo
echo Compile the C code
echo --------------------------
compile src/checkers.c -o obj/checkers.asm || abort_build

echo
echo Assemble the ASM code
echo --------------------------
assemble obj/checkers.asm -o obj/checkers.vbin || abort_build

echo
echo Convert the PNG textures
echo --------------------------
png2vircon assets/graphics/texture0.png -o obj/texture0.vtex || abort_build
png2vircon assets/graphics/texture1.png -o obj/texture1.vtex || abort_build
png2vircon assets/graphics/texture2.png -o obj/texture2.vtex || abort_build
png2vircon assets/graphics/texture3.png -o obj/texture3.vtex || abort_build
png2vircon src/fonts/Roboto_Regular_20.png -o obj/Roboto_Regular_20.vtex || abort_build

echo
echo Convert the WAV sounds
echo --------------------------
wav2vircon assets/sounds/start.wav -o obj/start.vsnd || abort_build
wav2vircon assets/sounds/select.wav -o obj/select.vsnd || abort_build
wav2vircon assets/sounds/good.wav -o obj/good.vsnd || abort_build
wav2vircon assets/sounds/wrong.wav -o obj/wrong.vsnd || abort_build
wav2vircon assets/sounds/winner.wav -o obj/winner.vsnd || abort_build
wav2vircon assets/sounds/loser.wav -o obj/loser.vsnd || abort_build
wav2vircon assets/sounds/menu.wav -o obj/menu.vsnd || abort_build
wav2vircon assets/sounds/drop.wav -o obj/drop.vsnd || abort_build
wav2vircon assets/sounds/draw.wav -o obj/draw.vsnd || abort_build
wav2vircon assets/music/checkers.wav -o obj/checkers_music.vsnd || abort_build

echo
echo Pack the ROM
echo --------------------------
packrom Checkers.xml -o "bin/Checkers.v32" || abort_build

echo
echo BUILD SUCCESSFUL
