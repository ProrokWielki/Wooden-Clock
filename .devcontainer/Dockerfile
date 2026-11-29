FROM alpine:3.24.4

RUN apk update && \
    apk add \ 
    include-what-you-use \
    g++ \
    gcc \ 
    gcc-arm-none-eabi\    
    g++-arm-none-eabi \
    cmake \ 
    make \
    ninja \ 
    compiler-rt \
    clang \
    clang-extra-tools \
    git \
    doxygen \
    py3-pip \
    py3-pytest \
    openocd \
    lcov\
    gdb \
    gdb-multiarch \
    gzip \ 
    allegro-dev \
    graphviz \
    gcompat \ 
    protobuf \
    openjdk8-jre \
    black \
    py3-flake8 \
    ruff 

RUN pip install protobuf grpcio-tools cmakelang platformio readelf --break-system-packages

RUN apk add ripgrep
RUN ln -s /usr/bin/rg /usr/bin/ripgrep
