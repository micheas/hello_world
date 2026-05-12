FROM alpine:3 as build

RUN apk update && apk add --no-cache binutils cmake make libgcc musl-dev gcc g++

COPY main.c /main.c
WORKDIR /
RUN gcc -static -s -o webserver main.c 


FROM scratch as webserver
COPY --from=build /webserver /webserver
ENTRYPOINT [ "/webserver" ]
EXPOSE 8080
