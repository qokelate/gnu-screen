
./autogen.sh
CC="gcc -static" ./configure --prefix=$PWD/build/amd64 --enable-static --disable-shared --enable-pam=no \
--with-builtin-terms=xterm,xterm-256color,vt100,screen \
--disable-database
make -j4
make install
