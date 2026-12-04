
./autogen.sh
CC="gcc -static" ./configure --prefix=$PWD/build/amd64 --enable-static --disable-shared --enable-pam=no
make -j4
make install
