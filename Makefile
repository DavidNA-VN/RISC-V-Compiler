CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra
RARS_JAR ?= rars1_6.jar
OBJS = main.o parser.o scanner.o reader.o charcode.o token.o error.o symtab.o semantics.o debug.o codegen.o optimizer.o
kplc: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@
-include $(OBJS:.o=.d)
.PHONY: clean test all
all: kplc
test: bench
ifneq ($(wildcard $(RARS_JAR)),)
	$(MAKE) rars
else
	@echo "RARS skipped. Use make rars RARS_JAR=/path/to/rars.jar"
endif
.PHONY: rars
rars: kplc
	python3 tests/run.py "$(RARS_JAR)" $(if $(VM_DIR),--vm "$(VM_DIR)")
clean:
	rm -f *.o *.d kplc

.PHONY: bench
bench: kplc
	python3 tests/bench.py

.PHONY: stress
stress: kplc
	python3 tests/stress.py
