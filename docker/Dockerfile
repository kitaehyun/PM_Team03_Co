FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    g++ \
    gcc \
    cmake \
    make \
    ninja-build \
    git \
    pkg-config \
    gdb \
    valgrind \
    libsfml-dev \
    libgl1-mesa-dev \
    libx11-6 \
    libxrandr2 \
    libudev1 \
    libopenal1 \
    fonts-dejavu \
    x11-apps \
    && rm -rf /var/lib/apt/lists/*

ARG UID=1000
ARG GID=1000

RUN if ! getent group ${GID} >/dev/null; then groupadd -g ${GID} developer; fi && \
    if ! id -u ${UID} >/dev/null 2>&1; then useradd -u ${UID} -g ${GID} -m -s /bin/bash developer; fi

USER ${UID}:${GID}
WORKDIR /app

CMD ["/bin/bash"]
