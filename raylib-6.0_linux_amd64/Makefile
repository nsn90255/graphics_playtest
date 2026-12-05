CC = gcc
SRC  = test.c
INCLUDE = -I./include
LIB = -L./lib -lraylib
BIN = binary
LD_FLAGS = LD_LIBRARY_PATH=./lib 

all: compile run
compile:
	${CC} ${SRC} ${INCLUDE} ${LIB} -o ${BIN}
run:
	${LD_FLAGS} ./${BIN}
