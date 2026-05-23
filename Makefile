# CppShort — Makefile для локальной разработки

SHELL := /bin/bash
BUILD_DIR := build
TOOLCHAIN := $(BUILD_DIR)/build/Debug/generators/conan_toolchain.cmake
CMAKE_FLAGS := -DCMAKE_TOOLCHAIN_FILE=$(TOOLCHAIN) -DCMAKE_BUILD_TYPE=Debug

# ─── Dependencies ───────────────────────────────────────────────

.PHONY: deps
deps:
	apt update && apt install -y \
		build-essential cmake git ccache \
		libpq-dev postgresql-server-dev-16 \
		libzstd-dev libssl-dev libnghttp2-dev \
		libkrb5-dev libldap2-dev python3-venv libhiredis-dev

# ─── Conan ──────────────────────────────────────────────────────

.PHONY: conan
conan:
	test -d .venv || python3 -m venv .venv
	. .venv/bin/activate && pip install conan
	. .venv/bin/activate && conan profile detect || true
	. .venv/bin/activate && conan install . --output-folder=$(BUILD_DIR) --build=missing -s build_type=Debug

# ─── CMake ──────────────────────────────────────────────────────

.PHONY: configure
configure: conan
	cmake $(CMAKE_FLAGS) -B $(BUILD_DIR)

# ─── Build targets ──────────────────────────────────────────────

.PHONY: build-auth build-link build-redirect build-all
build-auth: configure
	cmake --build $(BUILD_DIR) --target auth-service -j$(nproc)

build-link: configure
	cmake --build $(BUILD_DIR) --target link-service -j$(nproc)

build-redirect: configure
	cmake --build $(BUILD_DIR) --target redirect-service -j$(nproc)

build-all: configure
	cmake --build $(BUILD_DIR) -j$(nproc)

# ─── Run services ───────────────────────────────────────────────

.PHONY: run-auth run-link run-redirect
run-auth:
	cd $(BUILD_DIR)/services/auth-service/configs && \
		../auth-service -c config.yaml

run-link:
	cd $(BUILD_DIR)/services/link-service/configs && \
		../link-service -c config.yaml

run-redirect:
	cd $(BUILD_DIR)/services/redirect-service/configs && \
		../redirect-service -c config.yaml

# ─── Tests ──────────────────────────────────────────────────────

.PHONY: test test-unit test-integration test-integration-link test-integration-redirect
test-unit: build-all
	$(BUILD_DIR)/libs/slug/slug_test
	$(BUILD_DIR)/libs/bloom/bloom_test
	$(BUILD_DIR)/libs/lru/lru_test
	$(BUILD_DIR)/libs/ratelimit/ratelimit_test
	$(BUILD_DIR)/libs/snowflake/snowflake_test

test-integration-link: build-link
	. .venv/bin/activate && \
	pip install -r services/link-service/tests/requirements.txt && \
	. build/venv-utest/bin/activate && \
	PYTHONPATH=$(CURDIR)/build/_deps/userver-src/testsuite/pytest_plugins \
	pytest services/link-service/tests/ -v \
		--service-binary=$(CURDIR)/$(BUILD_DIR)/services/link-service/link-service \
		--postgresql="postgresql://cppshort:cppshort@localhost:5433/cppshort"

test-integration-redirect: build-redirect
	. .venv/bin/activate && \
	pip install -r services/link-service/tests/requirements.txt && \
	. build/venv-utest/bin/activate && \
	PYTHONPATH=$(CURDIR)/build/_deps/userver-src/testsuite/pytest_plugins \
	pytest services/redirect-service/tests/ -v \
		--service-binary=$(CURDIR)/$(BUILD_DIR)/services/redirect-service/redirect-service \
		--postgresql="postgresql://cppshort:cppshort@localhost:5433/cppshort"

test-integration: test-integration-link test-integration-redirect

test: test-unit test-integration

# ─── Docker ─────────────────────────────────────────────────────

.PHONY: docker-up docker-down docker-build
docker-build:
	docker compose build

docker-up:
	docker compose up

docker-down:
	docker compose down -v

# ─── Clean ──────────────────────────────────────────────────────

.PHONY: clean rebuild help
clean:
	rm -rf $(BUILD_DIR)

rebuild: clean build-all

help:
	@echo "Цели:"
	@echo "  make deps          — установить системные зависимости (Ubuntu)"
	@echo "  make conan         — создать venv, установить conan, скачать зависимости"
	@echo "  make configure     — conan + cmake configure"
	@echo "  make build-auth    — собрать auth-service"
	@echo "  make build-link    — собрать link-service"
	@echo "  make build-redirect — собрать redirect-service"
	@echo "  make build-all     — собрать всё"
	@echo "  make run-auth      — запустить auth-service"
	@echo "  make run-link      — запустить link-service"
	@echo "  make run-redirect  — запустить redirect-service"
	@echo "  make test          — запустить unit + integration тесты"
	@echo "  make test-integration-link    — интеграционные тесты link-service"
	@echo "  make test-integration-redirect — интеграционные тесты redirect-service"
	@echo "  make docker-up     — запустить docker compose"
	@echo "  make docker-down   — остановить docker compose"
	@echo "  make clean         — удалить build/"
	@echo "  make rebuild       — clean + build-all"
