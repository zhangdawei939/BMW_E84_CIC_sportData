CC      := gcc
CFLAGS  := -std=c99 -O2 -Wall -Wextra -Werror -pthread -Iinclude
LDFLAGS := -pthread -lm

CORE_SRCS := \
	src/f1_config.c \
	src/mem_pool.c \
	src/f1_watchdog.c \
	src/f1_collector.c \
	src/f1_idrive.c \
	src/f1_font.c \
	src/f1_renderer.c

EMU_SRCS := \
	cic_emu/emu_carmine_gfx.c \
	cic_emu/emu_v850_bus.c \
	cic_emu/emu_cic_os.c

BACKEND_SRCS := \
	src/f1_config.c \
	src/mem_pool.c \
	src/f1_collector.c \
	src/e84_shm_telemetry.c \
	cic_emu/emu_v850_bus.c \
	cic_emu/emu_cic_os.c

UI_SRCS := \
	src/f1_config.c \
	src/e84_shm_telemetry.c \
	src/f1_aa_font.c \
	src/f1_host_gfx.c \
	src/f1_theme_mgr.c \
	src/f1_menu.c

THEME_SOS := \
	build/themes/01_bmw_id7.so \
	build/themes/04_amg_super.so \
	build/themes/06_gt3_noon.so \
	build/themes/07_audi_runway.so \
	build/themes/08_lfa_bezel.so \
	build/themes/09_mclaren.so \
	build/themes/10_gtr_mfd.so \
	build/themes/13_amg_engine.so \
	build/themes/16_bmw_live.so

.PHONY: all smoke ut ut-cov test uat qa-fixes qa-r2 vm coverage asan tsan rollback-test verify-all themes dual test-plugins clean

all: build/test_smoke build/test_ut_suite build/test_f1_v2 build/test_e2e_uat build/test_qa_round1_fixes build/test_qa_round2_fixes build/cic_host_vm dual

build:
	mkdir -p build/frames build/cov build/obj build/themes build/bad_plugins

build/test_smoke: $(CORE_SRCS) $(EMU_SRCS) tests/test_smoke.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_smoke.c -o $@ $(LDFLAGS)

build/test_ut_suite: $(CORE_SRCS) $(EMU_SRCS) tests/test_ut_suite.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_ut_suite.c -o $@ $(LDFLAGS)

build/test_f1_v2: $(CORE_SRCS) $(EMU_SRCS) tests/test_f1_v2.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_f1_v2.c -o $@ $(LDFLAGS)

build/test_e2e_uat: $(CORE_SRCS) $(EMU_SRCS) tests/test_e2e_uat.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_e2e_uat.c -o $@ $(LDFLAGS)

build/test_qa_round1_fixes: $(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round1_fixes.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round1_fixes.c -o $@ $(LDFLAGS)

build/test_qa_round2_fixes: $(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round2_fixes.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round2_fixes.c -o $@ $(LDFLAGS)

build/cic_host_vm: $(CORE_SRCS) $(EMU_SRCS) cic_emu/cic_host_vm.c | build
	$(CC) $(CFLAGS) $(CORE_SRCS) $(EMU_SRCS) cic_emu/cic_host_vm.c -o $@ $(LDFLAGS)

build/themes:
	mkdir -p build/themes

build/bad_plugins:
	mkdir -p build/bad_plugins

# Dual-process decoupled backend + hot-pluggable frontend + 9 theme .so plugins
build/themes/%.so: themes/theme_%.c include/e84_theme_abi.h include/f1_host_gfx.h | build/themes
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -lm

build/bad_plugins/99_wrong_abi.so: tests/bad_abi_plugin.c include/e84_theme_abi.h | build/bad_plugins
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -lm

build/e84_telemetry_d: $(BACKEND_SRCS) src/e84_telemetry_d.c | build
	$(CC) $(CFLAGS) $(BACKEND_SRCS) src/e84_telemetry_d.c -o $@ $(LDFLAGS)

build/e84_dash_ui: $(UI_SRCS) src/e84_dash_ui.c | build
	$(CC) $(CFLAGS) $(UI_SRCS) src/e84_dash_ui.c -o $@ $(LDFLAGS) -ldl

build/test_theme_plugins_menu: $(UI_SRCS) tests/test_theme_plugins_menu.c | build
	$(CC) $(CFLAGS) $(UI_SRCS) tests/test_theme_plugins_menu.c -o $@ $(LDFLAGS) -ldl

themes: $(THEME_SOS) build/bad_plugins/99_wrong_abi.so

dual: build/e84_telemetry_d build/e84_dash_ui themes

test-plugins: dual build/test_theme_plugins_menu
	./build/test_theme_plugins_menu

# Tier 1: Fast 6-Gate Smoke Test (< 2s)
smoke: build/test_smoke build/cic_host_vm
	env -u BASH_ENV bash tests/test_smoke.sh

# Tier 2: Modular 7-Module Unit Test Suite (UT-01..UT-07)
ut: build/test_ut_suite
	./build/test_ut_suite

# Tier 2b: Combined UT + Exhaustive Coverage Report (gcov)
ut-cov:
	mkdir -p build/cov build/frames
	rm -f build/cov/* *.gcov
	$(CC) -std=c99 -O0 -g --coverage -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_ut_suite.c \
		-o build/cov/test_ut_cov $(LDFLAGS)
	$(CC) -std=c99 -O0 -g --coverage -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_exhaustive_full_coverage.c \
		-o build/cov/test_cov $(LDFLAGS)
	./build/cov/test_ut_cov
	./build/cov/test_cov
	gcov -b build/cov/test_ut_cov-f1_*.gcno build/cov/test_ut_cov-mem_pool.gcno > build/cov/gcov_ut_summary.txt
	gcov -b build/cov/test_cov-f1_*.gcno build/cov/test_cov-mem_pool.gcno > build/cov/gcov_summary.txt
	mv -f *.gcov build/cov/
	cat build/cov/gcov_ut_summary.txt

test: build/test_f1_v2
	./build/test_f1_v2

uat: build/test_e2e_uat
	./build/test_e2e_uat

qa-fixes: build/test_qa_round1_fixes
	./build/test_qa_round1_fixes

qa-r2: build/test_qa_round2_fixes
	./build/test_qa_round2_fixes

vm: build/cic_host_vm
	./build/cic_host_vm

coverage: ut-cov

asan: | build
	$(CC) -std=c99 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_ut_suite.c -o build/ut_asan $(LDFLAGS)
	$(CC) -std=c99 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_exhaustive_full_coverage.c -o build/test_asan $(LDFLAGS)
	$(CC) -std=c99 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_stress_multithread.c -o build/stress_asan $(LDFLAGS)
	$(CC) -std=c99 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round1_fixes.c -o build/qa_asan $(LDFLAGS)
	$(CC) -std=c99 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round2_fixes.c -o build/qa_r2_asan $(LDFLAGS)
	./build/ut_asan
	./build/test_asan
	./build/stress_asan
	./build/qa_asan
	./build/qa_r2_asan

tsan: | build
	$(CC) -std=c99 -O1 -g -fsanitize=thread -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_stress_multithread.c -o build/stress_tsan $(LDFLAGS)
	$(CC) -std=c99 -O1 -g -fsanitize=thread -Wall -Wextra -Werror -pthread -Iinclude \
		$(CORE_SRCS) $(EMU_SRCS) tests/test_qa_round1_fixes.c -o build/qa_tsan $(LDFLAGS)
	setarch $$(uname -m) -R ./build/stress_tsan
	setarch $$(uname -m) -R ./build/qa_tsan

rollback-test: build/cic_host_vm
	env -u BASH_ENV bash tests/test_shell_rollback.sh

verify-all: smoke ut ut-cov test uat qa-fixes qa-r2 asan tsan rollback-test vm
	env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim build/cic_host_vm

clean:
	rm -rf build *.gcov
