@echo off
REM Build script for Checkers for Vircon32.
REM Assumes compile, assemble, png2vircon, wav2vircon and packrom are on PATH.

REM create obj and bin folders if non existing, since
REM the development tools will not create them themselves
if not exist obj mkdir obj
if not exist bin mkdir bin

echo.
echo Compile the C code
echo --------------------------
compile src\checkers.c -o obj\checkers.asm || goto :failed

echo.
echo Assemble the ASM code
echo --------------------------
assemble obj\checkers.asm -o obj\checkers.vbin || goto :failed

echo.
echo Convert the PNG textures
echo --------------------------
png2vircon assets\graphics\texture0.png -o obj\texture0.vtex || goto :failed
png2vircon assets\graphics\texture1.png -o obj\texture1.vtex || goto :failed
png2vircon assets\graphics\texture2.png -o obj\texture2.vtex || goto :failed
png2vircon assets\graphics\texture3.png -o obj\texture3.vtex || goto :failed
png2vircon src\fonts\Roboto_Regular_20.png -o obj\Roboto_Regular_20.vtex || goto :failed

echo.
echo Convert the WAV sounds
echo --------------------------
wav2vircon assets\sounds\start.wav -o obj\start.vsnd || goto :failed
wav2vircon assets\sounds\select.wav -o obj\select.vsnd || goto :failed
wav2vircon assets\sounds\good.wav -o obj\good.vsnd || goto :failed
wav2vircon assets\sounds\wrong.wav -o obj\wrong.vsnd || goto :failed
wav2vircon assets\sounds\winner.wav -o obj\winner.vsnd || goto :failed
wav2vircon assets\sounds\loser.wav -o obj\loser.vsnd || goto :failed
wav2vircon assets\sounds\menu.wav -o obj\menu.vsnd || goto :failed
wav2vircon assets\sounds\drop.wav -o obj\drop.vsnd || goto :failed
wav2vircon assets\sounds\draw.wav -o obj\draw.vsnd || goto :failed
wav2vircon assets\music\checkers.wav -o obj\checkers_music.vsnd || goto :failed

echo.
echo Pack the ROM
echo --------------------------
packrom Checkers.xml -o "bin\Checkers.v32" || goto :failed
goto :succeeded

:failed
echo.
echo BUILD FAILED
exit /b %errorlevel%

:succeeded
echo.
echo BUILD SUCCESSFUL
exit /b

@echo on
