source "$(dirname "$0")/../bin/load-profile"
redo-ifchange manlive.c
"$CC" $CFLAGS -o "$3" manlive.c
