CC = gcc
SRC  = test.c
INCLUDE = -I./include
LIB = -L./lib -lraylib
BIN = binary
LD_FLAGS = LD_LIBRARY_PATH=./lib 
CFLAGS = -Wall -Wextra

all: compile run
compile:
	${CC} ${SRC} ${INCLUDE} ${LIB} -o ${BIN} ${CFLAGS}
run:
	${LD_FLAGS} ./${BIN}
