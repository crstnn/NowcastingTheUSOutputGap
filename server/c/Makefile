# Builds the nowcast model (MATLAB Coder output in generated/) into a shared
# library loaded by do_nowcast_c_interface.py. Same compiler flags MATLAB
# Coder used on the old Linux build VM. Needs only gcc and make.
#
#   make           -> gap_calc.so  (Linux; run by Heroku during the build)
#   make dll       -> gap_calc.dll (Windows, MinGW gcc)

# Always gcc, never make's default "cc"; override with: make CC=...
CC      := gcc
CFLAGS  := -fwrapv -fPIC -O3 -fno-loop-optimize -fno-aggressive-loop-optimizations -DMODEL=gap_calc -Igenerated
SOURCES := $(wildcard generated/*.c)

gap_calc.so: $(SOURCES)
	$(CC) $(CFLAGS) -shared -Wl,--no-undefined -o $@ $(SOURCES) -lm

dll: gap_calc.dll
gap_calc.dll: $(SOURCES)
	$(CC) $(CFLAGS) -shared -o $@ $(SOURCES) -lm

clean:
	rm -f gap_calc.so gap_calc.dll

.PHONY: dll clean
