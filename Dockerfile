# ========================
# 1. Build Stage
# ========================
FROM debian:bullseye-slim AS builder

ENV DEBIAN_FRONTEND=noninteractive

# Install build dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    uuid-dev \
    qttools5-dev-tools \
    libqt5webkit5-dev \
    libqt5svg5-dev \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Copy source files
WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY lib/ lib/
COPY src/ src/

# Fix the format header issue by replacing it with sstream
RUN sed -i 's/#include <format>/#include <sstream>/' src/server.cc

# Build the application
RUN mkdir build && \
    cd build && \
    cmake .. && make -j$(nproc)

# ========================
# 2. Runtime Stage
# ========================
FROM debian:bullseye-slim

# Install runtime dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    libqt5webkit5 \
    libqt5core5a \
    libqt5gui5 \
    libqt5network5 \
    libqt5widgets5 \
    libqt5svg5 \
    && rm -rf /var/lib/apt/lists/*

# Copy built application and required files
WORKDIR /app
COPY --from=builder /app/build/web2paper /app/web2paper
COPY assets/ /app/assets/
COPY preview.html /app/preview.html

# Expose port 8080
EXPOSE 8080

# Run the application
CMD ["./web2paper"]