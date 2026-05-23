FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential cmake git ccache \
    libpq-dev postgresql-server-dev-16 \
    libzstd-dev libssl-dev libnghttp2-dev \
    libkrb5-dev libldap2-dev python3 python3-pip python3-venv libhiredis-dev\
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY conanfile.txt conanfile.txt
RUN python3 -m venv .venv && \
    . .venv/bin/activate && \
    pip install conan && \
    . .venv/bin/activate && conan profile detect && \
    . .venv/bin/activate && conan install . --output-folder=build --build=missing -s build_type=Release
COPY . .
RUN cmake -DCMAKE_TOOLCHAIN_FILE=build/build/Release/generators/conan_toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release -B build && \
    cmake --build build --target auth-service -j$(nproc)

FROM ubuntu:24.04

RUN apt-get update && apt-get install -y libssl3 libzstd1 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /app/build/services/auth-service/auth-service /usr/local/bin/
COPY services/auth-service/configs /etc/auth-service/
COPY services/auth-service/entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

EXPOSE 8081
ENTRYPOINT ["/entrypoint.sh"]
