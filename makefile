C=gcc
CWIN=i686-w64-mingw32-gcc
CSRC=src/main.c src/player.c src/save.c src/utils.c
COUTLF=life-c
COUTL=build-linux/${COUTLF}


PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

install: linux
	@install -m 755 ${COUTL} ${BINDIR}/${COUTLF}

uninstall:
	@rm -f ${BINDIR}/${COUTLF}

all: linux windows

linux:
	@mkdir -p build-linux
	@${C} ${CSRC} -std=c23 -I/usr/local/include -o ${COUTL}

windows:
	@mkdir -p build-windows
	@${CWIN} ${CSRC} -std=c23 -I/usr/local/include -o build-windows/${COUTLF}

clean:
	@rm -rf build-linux
	@rm -rf build-windows