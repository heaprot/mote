CC="${CC:-cc}"
AR="${AR:-ar}"

TARGET="${TARGET:-$("$CC" -dumpmachine)}"
ARCH="${ARCH:-$("$CC" -dumpmachine | cut -d- -f1)}"

CFLAGS="${CFLAGS:+$CFLAGS }-std=c99 -pedantic -Wall -Wno-override-init -Werror -DARCH=$ARCH "
CFLAGS="$CFLAGS -masm=intel -D_POSIX_C_SOURCE=200809L"
LDFLAGS="${LDFLAGS:+$LDFLAGS }"

if [ "$MOTE_DEBUG" = true ]; then
    CFLAGS="-Og $CFLAGS -g"
else
    CFLAGS="-O2 $CFLAGS"
fi

dump()
{
    for VAR in "$@"
    do eval "export $VAR; printf 'export $VAR=%q\n' \"\$$VAR\""
    done
}

dump >"$3"      \
    CC          \
    AR          \
    TARGET      \
    ARCH        \
    CFLAGS      \
    LDFLAGS     \
    MOTE_DEBUG
