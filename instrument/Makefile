CC      := gcc
CFLAGS  := -std=c99 -O2 -Wall -Wextra -Werror -pthread -Iinclude
LDFLAGS := -pthread -lm
DUAL_HEADERS := $(wildcard include/*.h)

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

.PHONY: all smoke ut ut-cov test uat qa-fixes qa-r2 vm coverage asan tsan rollback-test verify-all themes dual test-plugins test-probes clean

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

build/e84_telemetry_d: $(BACKEND_SRCS) src/e84_telemetry_d.c $(DUAL_HEADERS) | build
	$(CC) $(CFLAGS) -DE84_ENABLE_SIM $(BACKEND_SRCS) src/e84_telemetry_d.c -o $@ $(LDFLAGS)

build/e84_dash_ui: $(UI_SRCS) src/e84_dash_ui.c $(DUAL_HEADERS) | build
	$(CC) $(CFLAGS) -DE84_ENABLE_SIM $(UI_SRCS) src/e84_dash_ui.c -o $@ $(LDFLAGS) -ldl

build/test_theme_plugins_menu: $(UI_SRCS) tests/test_theme_plugins_menu.c $(DUAL_HEADERS) | build
	$(CC) $(CFLAGS) $(UI_SRCS) tests/test_theme_plugins_menu.c -o $@ $(LDFLAGS) -ldl

build/test_e84_ioc_input: src/e84_ioc_input.c tests/test_e84_ioc_input.c $(DUAL_HEADERS) | build
	$(CC) $(CFLAGS) src/e84_ioc_input.c tests/test_e84_ioc_input.c -o $@ $(LDFLAGS)

build/test_e84_hmi_cache: src/e84_hmi_cache.c src/f1_config.c tests/test_e84_hmi_cache.c $(DUAL_HEADERS) \
		../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h | build
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

build/test_e84_moip_ro: src/e84_moip_ro.c tests/test_e84_moip_ro.c include/e84_moip_ro.h | build
	$(CC) $(CFLAGS) src/e84_moip_ro.c tests/test_e84_moip_ro.c -o $@ $(LDFLAGS)

build/e84_field_probe_host: src/e84_moip_ro.c src/e84_hmi_cache.c src/f1_config.c \
		../integration/e84-passive-probe/e84_field_probe.c $(DUAL_HEADERS) | build
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

themes: $(THEME_SOS) build/bad_plugins/99_wrong_abi.so

dual: build/e84_telemetry_d build/e84_dash_ui themes

test-plugins: dual build/test_theme_plugins_menu build/test_e84_ioc_input build/test_e84_hmi_cache
	./build/test_theme_plugins_menu
	./build/test_e84_ioc_input
	./build/test_e84_hmi_cache

# Read-only probe channels: MOIP client against a loopback ECU, plus a no-data host run
test-probes: build/test_e84_moip_ro build/e84_field_probe_host
	./build/test_e84_moip_ro
	mkdir -p build/field-probe-smoke
	sh -c './build/e84_field_probe_host -d 1 -p 1 -o build/field-probe-smoke; test $$? -eq 3'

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

verify-all: smoke ut ut-cov test uat qa-fixes qa-r2 asan tsan rollback-test vm test-probes
	env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim build/cic_host_vm

# The validated QNX GF/layermanager adapter and link libraries live in the local E84 workspace.
QNX_CC ?= qnx6-sh4-gcc
QNX_NATIVE_DIR ?=
CIC_USB_ENCODER ?=
QNX_FLAGS := -std=c99 -O2 -D_QNX_SOURCE -ml -m4a -matomic-model=hard-llcs -Iinclude
QNX_LINK := -Wl,--hash-style=sysv
QNX_GFX_SRC := "$(QNX_NATIVE_DIR)/qnx_backend.c" "$(QNX_NATIVE_DIR)/lmgr.c" "$(QNX_NATIVE_DIR)/pixels.c"
QNX_GFX_LINK := -L"$(QNX_NATIVE_DIR)" -Wl,-l:libproject_qnxapp_collect_srvlayermanager_client.so -Wl,-l:libgf.so.1 -lm

PROBE_SRC := ../integration/e84-passive-probe
PROBE_NATIVE_DIR = $(if $(filter /%,$(QNX_NATIVE_DIR)),$(QNX_NATIVE_DIR),instrument/$(QNX_NATIVE_DIR))
PROBE_QNX_FLAGS := $(filter-out -Iinclude,$(QNX_FLAGS)) -Iinstrument/include
.PHONY: qnx-passive-probe
qnx-passive-probe:
	test -n "$(QNX_NATIVE_DIR)"
	mkdir -p build/e84-passive-v2
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) $(QNX_LINK) -Wall -Wextra -Werror integration/e84-passive-probe/e84_probe_run.c -o instrument/build/e84-passive-v2/e84_probe_run
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) $(QNX_LINK) -Wall -Wextra -Werror integration/e84-passive-probe/e84_ndr_probe.c -o instrument/build/e84-passive-v2/e84_ndr_probe
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) -I"$(PROBE_NATIVE_DIR)" integration/e84-passive-probe/e84_probe_ui.c \
		instrument/src/e84_shm_telemetry.c instrument/src/f1_aa_font.c instrument/src/f1_host_gfx.c \
		"$(PROBE_NATIVE_DIR)/qnx_backend.c" "$(PROBE_NATIVE_DIR)/lmgr.c" "$(PROBE_NATIVE_DIR)/pixels.c" \
		$(QNX_LINK) -L"$(PROBE_NATIVE_DIR)" -Wl,-l:libproject_qnxapp_collect_srvlayermanager_client.so -Wl,-l:libgf.so.1 -lm \
		-o instrument/build/e84-passive-v2/e84_probe_ui
	python3 $(PROBE_SRC)/build_probe_zip.py build/e84-passive-v2 build/E84_PASSIVE_PROBE_V2_VALIDATION.zip

.PHONY: qnx-field-probe
qnx-field-probe:
	mkdir -p build/e84-field-v3
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) $(QNX_LINK) -Wall -Wextra -Werror \
		instrument/src/e84_moip_ro.c instrument/src/e84_hmi_cache.c instrument/src/f1_config.c \
		integration/e84-passive-probe/e84_field_probe.c -lsocket -lm \
		-o instrument/build/e84-field-v3/e84_field_probe
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) $(QNX_LINK) -Wall -Wextra -Werror \
		integration/e84-passive-probe/e84_probe_run.c -o instrument/build/e84-field-v3/e84_probe_run
	python3 $(PROBE_SRC)/build_probe_zip.py build/e84-field-v3 build/E84_FIELD_PROBE_V3_VALIDATION.zip v3

.PHONY: qnx-ioc-capture
qnx-ioc-capture:
	mkdir -p build/ioc-capture
	cd .. && $(QNX_CC) $(QNX_FLAGS) -Wall -Wextra -Werror $(QNX_LINK) integration/e84_ioc_capture.c -o instrument/build/ioc-capture/e84_ioc_capture
	cp ../integration/e84_ioc_capture.ksh build/ioc-capture/
	cp ../integration/E84_IOC_CAPTURE.md build/ioc-capture/

.PHONY: qnx-ioc-auto-usb
qnx-ioc-auto-usb: qnx-ioc-capture
	test -f "$(CIC_USB_ENCODER)"
	mkdir -p build/e84-ioc-auto-usb/ioc-capture
	cp build/ioc-capture/e84_ioc_capture build/e84-ioc-auto-usb/ioc-capture/
	cp ../integration/E84_IOC_USB_README.md build/e84-ioc-auto-usb/README.md
	printf '%s\n' 'E84 IOC unattended capture v2' > build/e84-ioc-auto-usb/E84-IOC-AUTO-V2.TAG
	python3 "$(CIC_USB_ENCODER)" ../integration/e84_ioc_usb_entry.ksh build/e84-ioc-auto-usb/copie_scr.sh
	cd build/e84-ioc-auto-usb && sha256sum copie_scr.sh E84-IOC-AUTO-V2.TAG README.md ioc-capture/e84_ioc_capture > SHA256SUMS
	cd build/e84-ioc-auto-usb && python3 -m zipfile -c ../E84_IOC_AUTO_USB.zip copie_scr.sh E84-IOC-AUTO-V2.TAG README.md SHA256SUMS ioc-capture

.PHONY: qnx-prd
qnx-prd:
	test -n "$(QNX_NATIVE_DIR)"
	mkdir -p build/qnx-prd
	cd .. && $(QNX_CC) $(PROBE_QNX_FLAGS) -Wall -Wextra -Werror instrument/src/f1_config.c \
		instrument/src/e84_shm_telemetry.c instrument/src/e84_hmi_cache.c instrument/src/e84_telemetry_d.c \
		$(QNX_LINK) -lm -o instrument/build/qnx-prd/e84_telemetry_d
	$(QNX_CC) $(QNX_FLAGS) -DE84_QNX_NATIVE -I"$(QNX_NATIVE_DIR)" $(UI_SRCS) src/e84_dash_ui.c src/e84_ioc_input.c \
		$(QNX_GFX_SRC) $(QNX_LINK) $(QNX_GFX_LINK) -o build/qnx-prd/e84_dash_ui

.PHONY: qnx-usb-validation
qnx-usb-validation: qnx-prd
	$(QNX_CC) $(QNX_FLAGS) $(QNX_LINK) src/e84_deploy_lock.c -o build/qnx-prd/e84_deploy_lock
	$(QNX_CC) $(QNX_FLAGS) -Os -Wall -Wextra -Werror -fPIC -fvisibility=hidden -shared \
		$(QNX_LINK) -Wl,-soname,E84SportData.so src/e84_sport_data.c -o build/qnx-prd/E84SportData.so
	$(QNX_CC) $(QNX_FLAGS) -I"$(QNX_NATIVE_DIR)" src/e84_usb_menu.c src/e84_ioc_input.c \
		src/e84_shm_telemetry.c src/f1_aa_font.c src/f1_host_gfx.c $(QNX_GFX_SRC) \
		$(QNX_LINK) $(QNX_GFX_LINK) -o build/qnx-prd/e84_usb_menu
	python3 ../deploy/usb_pack/build_validation_zips.py build

clean:
	rm -rf build *.gcov
