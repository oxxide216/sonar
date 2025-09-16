#!/usr/bin/sh

CFLAGS="-Wall -Wextra -Ilibs/winx/include -Ilibs/glass/include -Ilibs/glui/include"
LDFLAGS="-z execstack -lX11 -lGL -lGLEW -lm"
SRC="$(find src -name "*.c")"
WINX_SRC="$(find libs/winx/src -name "*.c")"
GLASS_SRC="$(find libs/glass/src -name "*.c")"
GLUI_SRC="$(find libs/glui/src -name "*.c")"

cc -o sonar $CFLAGS $LDFLAGS "${@:1}" $SRC $WINX_SRC $GLASS_SRC $GLUI_SRC
