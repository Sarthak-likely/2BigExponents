CC=gcc
F=-O3 -march=armv8-a+simd -mtune=cortex-a53 -ftree-vectorize -funroll-loops -flto -s
L=-flto -lm
T=2big
$(T): bigint.c bigintcli.c bigint.h
	$(CC) $(F) -o $@ bigint.c bigintcli.c $(L)
	@echo "✅ $@ $$(stat -c%s $@)B"
install: cp $T $(PREFIX)/bin/
clean: rm -f $T
.PHONY: install clean
