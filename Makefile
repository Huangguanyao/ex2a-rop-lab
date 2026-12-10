CC=gcc
CFLAGS=-O0 -g -fno-stack-protector -fno-pie -no-pie -U_FORTIFY_SOURCE -z noexecstack -Wall
BIN=bin
all: $(BIN)/ret2text $(BIN)/ret2shellcode $(BIN)/ret2syscall $(BIN)/ret2libc $(BIN)/ret2csu
$(BIN):
	mkdir -p $(BIN)
$(BIN)/ret2text: src/ret2text.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@
$(BIN)/ret2shellcode: src/ret2shellcode.c | $(BIN)
	$(CC) $(CFLAGS) -z execstack $< -o $@
$(BIN)/ret2syscall: src/ret2syscall.c src/gadgets.S | $(BIN)
	$(CC) $(CFLAGS) $^ -o $@
$(BIN)/ret2libc: src/ret2libc.c src/gadgets.S | $(BIN)
	$(CC) $(CFLAGS) $^ -o $@
$(BIN)/ret2csu: src/ret2csu.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -rf $(BIN)
.PHONY: all clean
