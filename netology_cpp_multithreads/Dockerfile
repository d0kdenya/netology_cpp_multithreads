FROM ubuntu:16.04

RUN apt-get update && apt-get install -y gcc clang make

WORKDIR /app

COPY main.c /app/

RUN gcc main.c -o hello_gcc
RUN clang main.c -o hello_clang

CMD ["sh", "-c", "echo 'Запуск gcc:' && ./hello_gcc && echo 'Запуск clang:' && ./hello_clang"]
