FROM --platform=linux/amd64 ubuntu:16.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y gcc libc6-dev binutils python3 make file && rm -rf /var/lib/apt/lists/*
WORKDIR /lab
COPY . /lab
RUN make clean all
CMD ["bash"]
