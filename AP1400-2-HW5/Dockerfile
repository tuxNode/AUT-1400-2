FROM ubuntu:24.04

RUN apt-get -qq update \
    && apt-get -qq install --no-install-recommends \
       build-essential \
       cmake \
       ninja-build \
       git \
       curl \
       ca-certificates \
       libftxui-dev \
       libgtest-dev \
       libgmock-dev \
       openssh-server \
       sudo \
       rsync \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# install xmake
RUN curl -fsSL https://xmake.io/shget.text | bash
ENV PATH="/root/.local/bin:${PATH}"

# setup ssh for use ubuntu, password 1234
RUN useradd -rm -d /home/ubuntu -s /bin/bash -g root -G sudo -u 1000 ubuntu
RUN echo 'ubuntu:1234' | chpasswd
RUN service ssh start
EXPOSE 22

# build the project
WORKDIR /usr/src/app
COPY . .
RUN xmake f -y \
    && xmake -y

CMD ["./build/linux/x86_64/release/main"]
