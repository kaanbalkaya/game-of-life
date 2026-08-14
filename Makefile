INC_DIR = include
SRC_DIR = src
build:
	gcc ${SRC_DIR}/*.c -lSDL3 -I${INC_DIR} -o test
run:
	./test
clean:
	rm test
