MUSL_CC ?= musl-gcc
CFLAGS ?= -O2 -Wall -Wextra -Wno-unused-parameter -static -pthread
TARGET := build/nilix_syscall_bench

.PHONY: all clean

all: $(TARGET)

$(TARGET): nilix_syscall_bench.c
	@mkdir -p build
	$(MUSL_CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build
