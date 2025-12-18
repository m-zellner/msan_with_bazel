FROM ubuntu:25.10

#
# General setup
#
RUN apt-get update && apt-get install -y \
  curl \
  wget \ 
  git \
  cmake \
  tar

#
# Install go for buildifier
#
RUN wget https://go.dev/dl/go1.25.0.linux-amd64.tar.gz \
  && tar -C /usr/local -xzf go1.25.0.linux-amd64.tar.gz

#
# Install buildifier for bazel as ubuntu
#
USER ubuntu
RUN /usr/local/go/bin/go install github.com/bazelbuild/buildtools/buildifier@latest
ENV PATH="$PATH:/home/ubuntu/go/bin"
USER root

#
# Add sources for bazel
#
RUN apt-get update && apt-get install -y \
  apt-transport-https \
  gnupg \
  && curl -fsSL https://bazel.build/bazel-release.pub.gpg | gpg --dearmor >bazel-archive-keyring.gpg \ 
  && mv bazel-archive-keyring.gpg /usr/share/keyrings \
  && echo "deb [arch=amd64 signed-by=/usr/share/keyrings/bazel-archive-keyring.gpg] https://storage.googleapis.com/bazel-apt stable jdk1.8" | tee /etc/apt/sources.list.d/bazel.list

#
# Install tools
#
RUN apt-get update && apt-get install -y \
  bazel \
  valgrind 


# Install dev tools for building msan
RUN apt-get update && apt-get install -y \
  ninja-build \
  clang \
  libclang-dev \
  libunwind-dev \
  libcurl4-openssl-dev \
  libzstd-dev \
  build-essential \
  && ln -s /usr/bin/llvm-symbolizer-3.8 /usr/bin/llvm-symbolizer \
  && rm -rf /var/lib/apt/lists/*s

#
# Setup workspace dir and clone llvm
#
WORKDIR /usr/src
RUN git clone --depth 1 https://github.com/llvm/llvm-project.git -b llvmorg-20.1.8

# Not researched further but it seems like this was set to 30 by default.
# To be able to compile on Ubuntu25.10 28 is needed because otherwise the memory layout doesnt fit
RUN sysctl vm.mmap_rnd_bits=28

#
# Build step for msan 
#

# CC=clang CXX=clang++ is mandatory
# -S runtimes needed because otherwise parts of llvm are msan instrumented which should not.
# -DLIBCXXABI_USE_LLVM_UNWINDER=OFF 
# -DCOMPILER_RT_USE_LLVM_UNWINDER=OFF 
# needed because of https://github.com/llvm/llvm-project/commit/8f90e6937a1fac80873bb2dab5f382c82ba1ba4e#diff-0a4403647f38179802bfca73e76a44a16c29202a2b611057cb0a7ed910d31ac8R199
RUN cd llvm-project \
  && CC=clang CXX=clang++ cmake -G Ninja  \
    -S runtimes \
    -B msan_out \
    -DCMAKE_BUILD_TYPE=Release \
    -DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi" \
    -DLIBCXXABI_USE_LLVM_UNWINDER=OFF \
    -DCOMPILER_RT_USE_LLVM_UNWINDER=OFF \
    -DLLVM_USE_SANITIZER=MemoryWithOrigins \
  && cd msan_out \
  && ninja

RUN cp -r llvm-project/msan_out msan_out \
    && rm -rd llvm-project

#
# libcxx and libcxxabi are now available in
# /usr/src/llvm-project/msan_out
#