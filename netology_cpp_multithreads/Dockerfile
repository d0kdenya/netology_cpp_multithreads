FROM ubuntu:16.04

RUN apt-get update && apt-get install -y gcc

WORKDIR /app

COPY netology_cpp_multithreads.cpp /app/hello.c

RUN gcc hello.c -o hello

CMD ["./hello"]