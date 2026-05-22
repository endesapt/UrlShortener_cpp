# CppShort

High-performance URL shortener on C++17 with userver framework.

## Quick Start

```bash
make deps          # system dependencies (Ubuntu)
make build-all     # conan + cmake + build everything
make test          # run unit tests
```

## Make Targets

| Target | Description |
|--------|-------------|
| `make deps` | Install system dependencies (Ubuntu) |
| `make conan` | Create venv, install conan, download dependencies |
| `make configure` | Conan + CMake configure |
| `make build-link` | Build link-service |
| `make build-redirect` | Build redirect-service |
| `make build-all` | Build all targets |
| `make run-link` | Run link-service (port 8082) |
| `make run-redirect` | Run redirect-service (port 8083) |
| `make test` | Run unit tests |
| `make docker-up` | Start docker compose |
| `make docker-down` | Stop docker compose |
| `make clean` | Remove build/ |
| `make rebuild` | Clean + build-all |
| `make help` | Show all targets |

## Docker

```bash
make docker-up     # build and start all services
make docker-down   # stop and remove volumes
```

## Project Structure

- `services/link-service` — POST/GET/DELETE /api/links
- `services/redirect-service` — GET /{slug} → 302 redirect
- `libs/` — slug, bloom filter, LRU cache, rate limiter
- `configs/` — service configuration files
