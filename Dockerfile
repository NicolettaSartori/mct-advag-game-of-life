# syntax=docker/dockerfile:1

# ---- Basis: Toolchain (GCC 14 = C++23) + SFML-Abhängigkeiten ----
FROM ubuntu:24.04 AS base
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential g++-14 cmake ninja-build git ca-certificates \
        libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
        libfreetype-dev libharfbuzz-dev libopengl-dev libgl1-mesa-dev \
    && rm -rf /var/lib/apt/lists/*
ENV CC=gcc-14 CXX=g++-14
WORKDIR /app

# ---- Dev: Quellcode wird per Volume eingehängt (siehe compose.yaml) ----
FROM base AS dev
RUN apt-get update && apt-get install -y --no-install-recommends \
        gdb xvfb mesa-utils libgl1-mesa-dri x11-apps \
    && rm -rf /var/lib/apt/lists/*
CMD ["bash"]

# ---- Build: SFML 3.1.0 wird per FetchContent geladen und statisch gelinkt ----
FROM base AS build
COPY CMakeLists.txt main.cpp ./
COPY src ./src
COPY benchmarks ./benchmarks
RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --target ConwaysGameOfLife

# ---- Runtime: schlankes Image mit Laufzeit-Libs ----
FROM ubuntu:24.04 AS runtime
RUN apt-get update && apt-get install -y --no-install-recommends \
        libx11-6 libxrandr2 libxcursor1 libxi6 libudev1 libfreetype6 libharfbuzz0b \
        libopengl0 libgl1 libgl1-mesa-dri \
    && rm -rf /var/lib/apt/lists/*
COPY --from=build /app/build/ConwaysGameOfLife /usr/local/bin/ConwaysGameOfLife
CMD ["ConwaysGameOfLife"]
