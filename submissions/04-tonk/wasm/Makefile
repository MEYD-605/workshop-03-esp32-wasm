# gifapp.wasm — the Tonk pet wasm REACTOR (decoder + embedded Tonk celebrate.gif).
# Same shared core as the browser build (gifcore.cpp + vendored AnimatedGIF),
# compiled to a zero-import wasm32 reactor that WAMR runs on the ESP32-S3.
#
#   make            # build gifapp.wasm (emcc; falls back target below)
#   make verify     # decode under wasmtime — selftest must print 6291556 (96x100)
#   make zig        # alt build via zig wasm32-wasi (P'Nat's original toolchain)
#
# Exports: gifapp_run / gifapp_width / gifapp_height / gifapp_fb / gifapp_selftest
CORE   = gifapp.cpp gifcore.cpp AnimatedGIF/AnimatedGIF.cpp
INC    = -I . -I AnimatedGIF -include compat.h
CFLAGS = -O2 -g0 -DNO_SIMD -fno-exceptions -fno-rtti -fno-jump-tables
EXPORTS= _gifapp_run,_gifapp_width,_gifapp_height,_gifapp_fb,_gifapp_selftest

.PHONY: all verify zig clean
all: gifapp.wasm

# emcc standalone-wasi reactor (no JS glue) — what this submission ships, verified.
gifapp.wasm: $(CORE) gif_data.h
	emcc $(CFLAGS) $(INC) --no-entry -sSTANDALONE_WASM=1 -sPURE_WASI=1 \
	  -sEXPORTED_FUNCTIONS=$(EXPORTS) -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=2MB \
	  $(CORE) -o $@
	@ls -la $@

# P'Nat's original toolchain: zig wasm32-wasi reactor (needs zig >= 0.14).
zig: $(CORE) gif_data.h
	zig c++ -target wasm32-wasi -mexec-model=reactor -Wl,--strip-all \
	  -Wl,-z,stack-size=131072 -Wl,--initial-memory=524288 -Wl,--max-memory=2097152 \
	  $(addprefix -Wl$(comma)--export=,gifapp_run gifapp_width gifapp_height gifapp_fb gifapp_selftest) \
	  $(CFLAGS) $(INC) $(CORE) -o gifapp.wasm

verify: gifapp.wasm
	@echo "selftest (want 6291556 = 96x100): $$(wasmtime run --invoke gifapp_selftest gifapp.wasm 2>/dev/null | tail -1)"
	@echo "gifapp_run frames (Tonk celebrate=4): $$(wasmtime run --invoke gifapp_run gifapp.wasm 2>/dev/null | tail -1)"

clean:
	rm -f gifapp.wasm
