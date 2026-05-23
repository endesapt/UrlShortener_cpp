FROM ubuntu:24.04 AS builder
RUN apt-get update && apt-get install -y \
    build-essential cmake git

COPY Makefile Makefile
RUN make deps

WORKDIR /app
COPY conanfile.txt conanfile.txt
RUN make conan
COPY . .
RUN make configure && make build-link-service

FROM ubuntu:24.04

RUN apt-get update && apt-get install -y libpq5 libssl3 libnghttp2-14 libkrb5-3 libldap2 libzstd1 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /app/build/services/link-service/link-service /usr/local/bin/
COPY services/link-service/configs /etc/link-service/
COPY services/link-service/entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

EXPOSE 8082
ENTRYPOINT ["/entrypoint.sh"]
