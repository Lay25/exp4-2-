cc=gcc
SRC=ex-4-5.c
OBJ= ex-4-5.o
BIN= a

all: $(BIN)

$(BIN) : $(OBJ)
	$(cc) -o $< $@


