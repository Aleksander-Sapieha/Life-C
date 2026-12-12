C=gcc
CW=i686-w64-mingw32-gcc
CSRC=src/main.c src/player.c src/save.c src/utils.c
COUTW=build-windows/life-c.exe
COUTLF=life-c
COUTL=build-linux/${COUTLF}


PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

install: linux
	@install -m 755 ${COUTL} ${BINDIR}/${COUTLF}

uninstall:
	@rm -f ${BINDIR}/${COUTLF}

all: windows linux

windows:
	@mkdir -p build-windows
	@${CW} ${CSRC} -std=c23 -I/usr/local/include -o ${COUTW}

linux:
	@mkdir -p build-linux
	@${C} ${CSRC} -std=c23 -I/usr/local/include -o ${COUTL}

clean:
	@rm -rf build-windows
	@rm -rf build-linux