CC = gcc
SRC  = test.c
INCLUDE = -I./include
LIB = -L./lib -lraylib
BIN = binary
LD_FLAGS = LD_LIBRARY_PATH=./lib 
CFLAGS = -Wall -Wextra
ASAN = -fsanitize=address -fno-omit-frame-pointer

all: clean asan test
compile:
	${CC} ${SRC} ${INCLUDE} ${LIB} -o ${BIN} ${CFLAGS}
asan:
	${CC} ${SRC} ${INCLUDE} ${LIB} -o ${BIN} ${CFLAGS} ${ASAN}
test:
	${LD_FLAGS} ./${BIN}
clean:
	rm ${BIN}
