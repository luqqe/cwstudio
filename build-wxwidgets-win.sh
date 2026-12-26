cd ~/wxWidgets-3.4.0
make clean
for TARGET in i686-w64-mingw32 x86_64-w64-mingw32 x86_64-w64-mingw32ucrt
do
    ./configure --host=$TARGET --disable-shared --prefix=$HOME/$TARGET
    make -j16
    make install
    make clean
    cd "$HOME/$TARGET/lib"
    for f in libwx*-"$TARGET".a; do
	[ -f "$f" ] || continue
	ln -s $f "${f%-"$TARGET".a}.a"
    done
    cd ~/wxWidgets-3.4.0
    make clean
done
