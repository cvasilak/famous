CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra -std=c11
LDLIBS  ?= -lcurl

famous: famous.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f famous

.PHONY: clean
