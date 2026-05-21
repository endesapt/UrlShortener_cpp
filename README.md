# CppShort

High-performance URL shortener on C++17 with userver framework.

## Prerequisites

```bash
sudo apt update && sudo apt install -y \
    build-essential cmake git ccache \
    libpq-dev postgresql-server-dev-16 \
    libzstd-dev libssl-dev libnghttp2-dev \
    libkrb5-dev libldap2-dev python3-venv
```

## Build

### 1. Setup Python virtual environment and Conan

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install conan
```

### 2. Install dependencies via Conan

```bash
conan install . --output-folder=build --build=missing -s build_type=Debug
```

### 3. Configure with CMake

```bash
cmake \
  -DCMAKE_TOOLCHAIN_FILE=build/build/Debug/generators/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Debug \
  -B build
```

### 4. Build

```bash
cmake --build build --target link-service -j$(nproc)
```

## Run

```bash
./build/services/link-service/link-service \
  -c build/services/link-service/configs/config.yaml
```

## Quick rebuild

```bash
cmake --build build --target link-service -j$(nproc)
```

## Full clean rebuild

```bash
rm -rf build && \
conan install . --output-folder=build --build=missing -s build_type=Debug && \
cmake -DCMAKE_TOOLCHAIN_FILE=build/build/Debug/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug -B build && \
cmake --build build --target link-service -j$(nproc)
```

## Project Structure

- `services/link-service` - HTTP service for link management
- `libs/` - Shared libraries (slug, bloom filter, LRU cache, rate limiter)
- `configs/` - Service configuration files


